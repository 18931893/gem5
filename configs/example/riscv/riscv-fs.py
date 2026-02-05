# 导入argparse模块，用于解析命令行参数
import argparse
# 导入sys模块，用于获取Python解释器的相关信息
import sys
# 从os模块导入path子模块，用于路径相关的操作
from os import path

# 导入m5模块，这是gem5模拟器的核心模块
import m5
# 从m5.defines模块导入buildEnv，用于获取构建环境的相关信息
from m5.defines import buildEnv
# 从m5.objects模块导入所有对象，这些对象是gem5模拟器中用于构建系统的基本组件
from m5.objects import *
 
# 从m5.util模块导入addToPath、fatal和warn函数
from m5.util import (
    addToPath,
    fatal,
    warn,
)
# 从m5.util.fdthelper模块导入FdtNode和FdtState类，用于操作设备树
from m5.util.fdthelper import *
 
# 从gem5.utils.requires模块导入requires函数，用于检查gem5的依赖项
from gem5.utils.requires import requires
 
# 将../../添加到Python的模块搜索路径中
addToPath("../../")
 
# 从common模块导入多个类和函数，这些是用于配置和运行模拟的通用组件
from common import (
    CacheConfig,
    CpuConfig,
    MemConfig,
    ObjectList,
    Options,
    Simulation,
)
# 从common.Benchmarks模块导入多个基准测试类
from common.Benchmarks import *
# 从common.Caches模块导入多个缓存类
from common.Caches import *
# 从common.FSConfig模块导入FSConfig类
from common.FSConfig import *
# 从common.SysPaths模块导入SysPaths类
from common.SysPaths import *
# 从ruby模块导入Ruby类，Ruby是gem5中的一个组件，用于支持Ruby内存系统的模拟
from ruby import Ruby
 
# 检查是否在编译gem5时包含了RISC-V ISA
requires(isa_required=ISA.RISCV)
 
# ------------------------- Usage Instructions ------------------------- #
# Common system confirguration options (cpu types, num cpus, checkpointing
# etc.) should be supported
#
# Ruby not supported in this config file. Not tested on RISC-V FS Linux (as
# of 25 March 2021).
#
# Options (Full System):
# --kernel (required):          Bootloader + kernel binary if no --bootloader
#                               is specified, kernel only binary otherwise
# --bootloader (optional):      Bootloader (OpenSBI: fw_jump.elf)
# --disk-image (optional):      Path to disk image file. Not needed if using
#                               ramfs (might run into issues though).
# --virtio-rng (optional):      Enable VirtIO entropy source device
# --command-line (optional):    Specify to override default.
# --dtb-filename (optional):    Path to DTB file. Auto-generated if empty.
# --bare-metal (boolean):       Use baremetal Riscv (default False). Use this
#                               if bbl is built with "--with-dts" option.
#                               (do not forget to include bootargs in dts file)
# --riscv-32bits (boolean):     Use 32 bits core of Riscv CPU
#
# Not Used:
# --command-line-file, --script, --frame-capture, --os-type, --timesync,
# --dual, -b, --etherdump, --root-device, --ruby
 
 
# ----------------------- DTB Generation Function ---------------------- #
 
 
def generateMemNode(state, mem_range):
    """
    生成设备树中的内存节点
    参数:
        state (FdtState): 设备树状态对象
        mem_range (AddrRange): 内存范围对象
    返回:
        FdtNode: 生成的内存节点
    """
    node = FdtNode(f"memory@{int(mem_range.start):x}")
    node.append(FdtPropertyStrings("device_type", ["memory"]))
    node.append(
        FdtPropertyWords(
            "reg",
            state.addrCells(mem_range.start)
            + state.sizeCells(mem_range.size()),
        )
    )
    return node
 
 
def generateDtb(system):
    """
    生成设备树文件
    参数:
        system (System): gem5系统对象
    返回:
        None
    """
    state = FdtState(addr_cells=2, size_cells=2, cpu_cells=1)
    root = FdtNode("/")
    root.append(state.addrCellsProperty())
    root.append(state.sizeCellsProperty())
    root.appendCompatible(["riscv-virtio"])
 
    for mem_range in system.mem_ranges:
        root.append(generateMemNode(state, mem_range))
 
    sections = [*system.cpu, system.platform]
 
    for section in sections:
        for node in section.generateDeviceTree(state):
            if node.get_name() == root.get_name():
                root.merge(node)
            else:
                root.append(node)
 
    node = FdtNode("chosen")
    node.append(FdtPropertyStrings("bootargs", [system.workload.command_line]))
    node.append(FdtPropertyStrings("stdout-path", ["/uart@10000000"]))
    root.append(node)
 
    fdt = Fdt()
    fdt.add_rootnode(root)
    fdt.writeDtsFile(path.join(m5.options.outdir, "device.dts"))
    fdt.writeDtbFile(path.join(m5.options.outdir, "device.dtb"))
 
 
 
# ----------------------------- Add Options ---------------------------- #
# 创建一个命令行参数解析器
parser = argparse.ArgumentParser()
# 添加通用选项
Options.addCommonOptions(parser, ISA.RISCV)
# 添加文件系统选项
Options.addFSOptions(parser)
# 添加参数 --bootloader，指定包含引导加载程序的文件
#parser.add_argument(
#    "--bootloader",
#    action="store",
#    type=str,
#    help="File that contains the bootloader",
#)
# 添加参数 --virtio-rng，启用 VirtIORng 设备
parser.add_argument(
    "--virtio-rng", action="store_true", help="Enable VirtIORng device"
)
# 添加参数 --semihosting，启用 RISC-V 半主机接口
parser.add_argument(
    "--semihosting",
    action="store_true",
    help="Enable the RISC-V semihosting interface",
)
# 添加参数 --semihosting-root，指定半主机模式下文件的根目录，默认值为 /some/invalid/root/directory
parser.add_argument(
    "--semihosting-root",
    default="/some/invalid/root/directory",
    type=str,
    help="The root directory for files exposed to semihosting",
)
# 添加参数 --riscv-32bits，指定是否使用 32 位的 Riscv CPU
parser.add_argument(
    "--riscv-32bits",
    action="store_true",
    help="Use 32 bits core of Riscv CPU",
)
# ---------------------------- Parse Options --------------------------- #
# 解析命令行参数
args = parser.parse_args()
# 如果没有指定 --kernel 参数，则报错
if not args.kernel:
    parser.error("--kernel argument is required")
 
# CPU and Memory
# 根据参数设置 CPU 类、内存模式和未来类
(CPUClass, mem_mode, FutureClass) = Simulation.setCPUClass(args)
# 确保 CPUClass 是 RiscvCPU 的子类
assert issubclass(CPUClass, RiscvCPU)
# 根据参数设置内存类
MemClass = Simulation.setMemClass(args)

# 获取 CPU 数量
np = args.num_cpus
print(f"[DEBUG] Number of CPUs: {args.num_cpus}")

# ---------------------------- Setup System ---------------------------- #
# 默认设置
system = System()
# 创建系统配置对象
mdesc = SysConfig(
    disks=args.disk_image,
    rootdev=args.root_device,
    mem=args.mem_size,
    os_type=args.os_type,
)
# 设置系统的内存模式
system.mem_mode = mem_mode

# 设置系统的内存范围
system.mem_ranges = [AddrRange(start=0x80000000, size=mdesc.mem())]
 
# 初始化 workload 参数
workload_args = dict()
# 如果启用了半主机模式
if args.semihosting:
    # 创建一个 RiscvSemihosting 对象
    workload_args["semihosting"] = RiscvSemihosting(
        files_root_dir=args.semihosting_root,
        cmd_line=args.kernel,
    )
# 如果是裸机模式
if args.bare_metal:
    # 创建一个 RiscvBareMetal 对象
    system.workload = RiscvBareMetal(**workload_args)
    # 设置引导加载程序
    system.workload.bootloader = args.kernel
# 如果没有指定引导加载程序
elif not args.bootloader:
    # 创建一个 RiscvLinux 对象
    system.workload = RiscvLinux(**workload_args)
    # 设置内核文件
    system.workload.object_file = args.kernel
# 否则
else:
    # 创建一个 RiscvBootloaderKernelWorkload 对象
    system.workload = RiscvBootloaderKernelWorkload(**workload_args)
    # 设置引导加载程序文件名
    system.workload.bootloader_filename = args.bootloader[0]
    # 设置内核文件
    system.workload.object_file = args.kernel
 
# 创建一个 IOXBar 对象
system.iobus = IOXBar()
# 创建一个 MemBus 对象
system.membus = MemBus()
 
# 设置系统端口
system.system_port = system.membus.cpu_side_ports
 
# HiFive Platform
system.platform = HiFive()
 
# RTCCLK (Set to 100MHz for faster simulation)
system.platform.rtc = RiscvRTC(frequency=Frequency("100MHz"))
# 设置平台的 CLINT 中断引脚
system.platform.clint.int_pin = system.platform.rtc.int_pin
# 设置平台的 PCI 主机 PIO
system.platform.pci_host.pio = system.iobus.mem_side_ports

# VirtIOMMIO
# 如果指定了磁盘映像
if args.disk_image:
    # 创建一个 CowDiskImage 对象
    image = CowDiskImage(child=RawDiskImage(read_only=False), read_only=False)
    # 设置映像文件
    image.child.image_file = mdesc.disks()[0]
    # 创建一个 RiscvMmioVirtIO 对象
    system.platform.disk = RiscvMmioVirtIO(
        vio=VirtIOBlock(image=image),
        interrupt_id=0x8,
        pio_size=4096,
        pio_addr=0x10008000,
    )
 
# VirtIORng
# 如果启用了 VirtIORng
if args.virtio_rng:
    # 创建一个 RiscvMmioVirtIO 对象
    system.platform.rng = RiscvMmioVirtIO(
        vio=VirtIORng(), interrupt_id=0x8, pio_size=4096, pio_addr=0x10007000
    )
 
# 创建一个 Bridge 对象
system.bridge = Bridge(delay="50ns")
# 设置桥的内存侧端口
system.bridge.mem_side_port = system.iobus.cpu_side_ports
# 设置桥的 CPU 侧端口
system.bridge.cpu_side_port = system.membus.mem_side_ports
# 设置桥的范围
system.bridge.ranges = system.platform._off_chip_ranges()
 
# 连接片上 IO
system.platform.attachOnChipIO(system.membus)
# 连接片外 IO
system.platform.attachOffChipIO(system.iobus)
# 连接 PLIC
system.platform.attachPlic()
# 设置核心数量
system.platform.setNumCores(np)
 
 
# ---------------------------- Default Setup --------------------------- #
 
# 设置整个系统的缓存行大小
system.cache_line_size = args.cacheline_size
 
# 创建一个顶级电压域
system.voltage_domain = VoltageDomain(voltage=args.sys_voltage)
 
# 为系统创建一个源时钟并设置时钟周期
system.clk_domain = SrcClockDomain(
    clock=args.sys_clock, voltage_domain=system.voltage_domain
)
 
# 创建一个 CPU 电压域
system.cpu_voltage_domain = VoltageDomain()
 
# 为 CPU 创建一个源时钟并设置时钟周期
system.cpu_clk_domain = SrcClockDomain(
    clock=args.cpu_clock, voltage_domain=system.cpu_voltage_domain
)
 
# 注意：尚未测试
if args.script is not None:
    system.readfile = args.script
 
system.init_param = args.init_param
 
# 初始化 CPU 列表
system.cpu = [
    CPUClass(clk_domain=system.cpu_clk_domain, cpu_id=i) for i in range(np)
]
 
# 如果指定了 riscv_32bits 参数，则将所有 CPU 的架构设置为 RV32
if args.riscv_32bits:
    for core in system.cpu:
        core.ArchISA.riscv_type = "RV32"
 
# 如果指定了 caches 或 l2cache 参数，则创建一个 IOCache
if args.caches or args.l2cache:
    # 默认情况下，IOCache 运行在系统时钟频率
    system.iocache = IOCache(addr_ranges=system.mem_ranges)
    system.iocache.cpu_side = system.iobus.mem_side_ports
    system.iocache.mem_side = system.membus.cpu_side_ports
# 如果没有指定 external_memory_system 参数，则创建一个 IOBridge
elif not args.external_memory_system:
    system.iobridge = Bridge(delay="50ns", ranges=system.mem_ranges)
    system.iobridge.cpu_side_port = system.iobus.mem_side_ports
    system.iobridge.mem_side_port = system.membus.cpu_side_ports
 
# 检查点生成的合理性检查
if args.simpoint_profile:
    if not ObjectList.is_noncaching_cpu(AtomicSimpleCPU):
        fatal("SimPoint generation should be done with atomic cpu")
    if np > 1:
        fatal("SimPoint generation not supported with more than one CPUs")
 
# 为每个 CPU 添加 SimPoint 探针和检查器
for i in range(np):
    if args.simpoint_profile:
        system.cpu[i].addSimPointProbe(args.simpoint_interval)
    if args.checker:
        system.cpu[i].addCheckerCpu()
    if not ObjectList.is_kvm_cpu(AtomicSimpleCPU):
        if args.bp_type:
            bpClass = ObjectList.bp_list.get(args.bp_type)
            system.cpu[i].branchPred = bpClass()
        if args.indirect_bp_type:
            IndirectBPClass = ObjectList.indirect_bp_list.get(
                args.indirect_bp_type
            )
            system.cpu[i].branchPred.indirectBranchPred = IndirectBPClass()
    system.cpu[i].createThreads()
 
# ----------------------------- PMA Checker ---------------------------- #
 
# 定义不可缓存的地址范围
uncacheable_range = [
    *system.platform._on_chip_ranges(),
    *system.platform._off_chip_ranges(),
]
 
# PMA 检查器可以在系统级（system.pma_checker）或 MMU 级（system.cpu[0].mmu.pma_checker）定义
# 它将由 RiscvTLB 的 Parent.any 代理解析
for cpu in system.cpu:
    cpu.mmu.pma_checker = PMAChecker(uncacheable=uncacheable_range)
 
# --------------------------- DTB Generation --------------------------- #
 
# 如果不是裸机模式，则设置 DTB 相关参数
if not args.bare_metal:
    # 如果 bbl 是使用 --with-dts 选项构建的，则默认 DTB 地址为 0x87E00000
    system.workload.dtb_addr = 0x87E00000
 
    # Linux 启动命令行参数
    if args.command_line:
        system.workload.command_line = args.command_line
    else:
        kernel_cmd = ["console=ttyS0", "root=/dev/vda", "rw"]
        system.workload.command_line = " ".join(kernel_cmd)
 
    # DTB 文件名（如果未指定，则自动生成）
    if args.dtb_filename:
        system.workload.dtb_filename = args.dtb_filename
    else:
        generateDtb(system)
        system.workload.dtb_filename = path.join(
            m5.options.outdir, "device.dtb"
        )
 
# ---------------------------- Default Setup --------------------------- #
 
# 如果启用了弹性跟踪并且没有指定检查点恢复，并且没有启用快速转发，则配置弹性跟踪
if (
    args.elastic_trace_en
    and args.checkpoint_restore == None
    and not args.fast_forward
):
    CpuConfig.config_etrace(CPUClass, system.cpu, args)
 
# 配置缓存
CacheConfig.config_cache(args, system)
 
# 配置内存
MemConfig.config_mem(args, system)
 
# 创建根节点
root = Root(full_system=True, system=system)
 
# 设置工作计数选项
Simulation.setWorkCountOptions(system, args)

# 运行模拟
Simulation.run(args, root, system, FutureClass)
