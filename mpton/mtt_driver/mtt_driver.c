#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/mm.h>
#include <linux/slab.h>
#include <linux/io.h>
#include <asm/csr.h>
#include <asm/page.h>

#define MODULE_NAME "mtt_driver"

// CSR Definitions
#define CSR_MTTP 0x181 // S-mode RW register (repurposed)

// MTT Table Configuration
#define MTT_L3_SIZE (512 * sizeof(unsigned long)) // 4KB
#define MTT_L2_SIZE (512 * sizeof(unsigned long)) // 4KB
// 32MB coverage per L2 entry (1 << 25)
// Segment 1: Low MMIO (0x0 - 0x20000000) -> 512MB
// Segment 2: PCI Area (0x2F000000 - 0x80000000)
// Segment 3: RAM (0x80000000 - 0x280000000) -> 8GB

static void *mtt_l3_virt = NULL;
static void *mtt_l2_virt = NULL;
static dma_addr_t mtt_l3_phys = 0;
static dma_addr_t mtt_l2_phys = 0;

static void fill_mtt_tables(unsigned long *l3, unsigned long *l2, dma_addr_t l2_phys)
{
    int i;
    
    // Clear tables
    memset(l3, 0, MTT_L3_SIZE);
    memset(l2, 0, MTT_L2_SIZE);
    
    // Link L3 -> L2 (Entry 0 of L3 points to L2)
    // Format: (PPN << 10) | Valid(1)
    l3[0] = ((l2_phys >> 12) << 10) | 1;
    
    printk(KERN_INFO "[%s] Linked L3[0] -> L2 (Phys: 0x%llx)\n", MODULE_NAME, (unsigned long long)l2_phys);

    // Fill L2 Table (Permissions)
    // Value: (3UL << 17) | 0xCF (R, W, X, Valid)
    // 3UL << 17 sets the "mode" bits (if any) or reserved bits?
    // Based on previous OpenSBI code: (3UL << 17) | 0xCF
    // 0xCF = 1100 1111 -> V=1, R=1, W=1, X=1, U=0, G=0, A=1, D=1?
    // Let's stick to the pattern used in OpenSBI.
    
    // Segment 1: Low MMIO (0 - 512MB) -> Indices 0-15
    for (i = 0; i < 16; i++) {
        l2[i] = (3UL << 17) | 0xCF; 
    }

    // Segment 2: PCI Area (0x2F000000 - 0x80000000) -> Indices 23-63
    for (i = 23; i < 64; i++) {
        l2[i] = (3UL << 17) | 0xCF;
    }

    // Segment 3: RAM (0x80000000 - 0x280000000) -> Indices 64-319
    for (i = 64; i < 320; i++) {
        l2[i] = (3UL << 17) | 0xCF;
    }
    
    // Gap Fixes (as done in OpenSBI)
    // Gap between Low MMIO and PCI (0x20000000 - 0x2F000000)
    for (i = 16; i < 23; i++) {
         l2[i] = (3UL << 17) | 0xCF;
    }
    
    printk(KERN_INFO "[%s] L2 Table Filled.\n", MODULE_NAME);
}

static int __init mtt_driver_init(void)
{
    unsigned long mttp_val;
    
    printk(KERN_INFO "[%s] Initializing MTT Driver...\n", MODULE_NAME);

    // Allocate memory for tables (must be physically contiguous)
    // Using kmalloc with GFP_DMA32 or GFP_KERNEL to ensure we get a valid pointer
    // Actually, we need physical address for MTTP.
    
    mtt_l3_virt = (void *)__get_free_pages(GFP_KERNEL | __GFP_ZERO, 0); // 1 page (4KB)
    if (!mtt_l3_virt) {
        printk(KERN_ERR "[%s] Failed to allocate L3 table\n", MODULE_NAME);
        return -ENOMEM;
    }
    mtt_l3_phys = virt_to_phys(mtt_l3_virt);

    mtt_l2_virt = (void *)__get_free_pages(GFP_KERNEL | __GFP_ZERO, 0); // 1 page (4KB)
    if (!mtt_l2_virt) {
        printk(KERN_ERR "[%s] Failed to allocate L2 table\n", MODULE_NAME);
        free_pages((unsigned long)mtt_l3_virt, 0);
        return -ENOMEM;
    }
    mtt_l2_phys = virt_to_phys(mtt_l2_virt);

    printk(KERN_INFO "[%s] Allocated L3 at Virt: %p, Phys: 0x%llx\n", MODULE_NAME, mtt_l3_virt, (unsigned long long)mtt_l3_phys);
    printk(KERN_INFO "[%s] Allocated L2 at Virt: %p, Phys: 0x%llx\n", MODULE_NAME, mtt_l2_virt, (unsigned long long)mtt_l2_phys);

    // Fill Tables
    fill_mtt_tables((unsigned long *)mtt_l3_virt, (unsigned long *)mtt_l2_virt, mtt_l2_phys);

    // Enable MTT via CSR
    // Mode 2 (Smmpt52) = 2UL << 60
    // PPN = mtt_l3_phys >> 12
    mttp_val = (2UL << 60) | (mtt_l3_phys >> 12);
    
    printk(KERN_INFO "[%s] Writing MTTP CSR with 0x%lx\n", MODULE_NAME, mttp_val);
    
    // Inline assembly to write CSR
    // Note: We need to ensure we are in S-mode (Kernel runs in S-mode)
    // and that the CSR is accessible.
    // 0x3f0 is CSR_MTTP (or similar custom CSR).
    // Linux kernel might not know this CSR name, so we use numeric.
    
    // Check if we can write to it. If we crash here, it means illegal instruction
    // (e.g., CSR not accessible in S-mode or delegated).
    // But gem5 should allow it if configured correctly.
    
    // Safety barrier
    asm volatile("sfence.vma" ::: "memory");
    
    // Write CSR (Using custom CSR 0x555 as alias to MTTP to bypass S-mode restriction)
    asm volatile("csrw 0x555, %0" :: "r"(mttp_val));
    
    printk(KERN_INFO "[%s] MTT Enabled Successfully!\n", MODULE_NAME);

    return 0;
}

static void __exit mtt_driver_exit(void)
{
    // Disable MTT before unloading
    printk(KERN_INFO "[%s] Disabling MTT...\n", MODULE_NAME);
    asm volatile("csrw 0x555, x0");
    
    // Free memory
    if (mtt_l3_virt) free_pages((unsigned long)mtt_l3_virt, 0);
    if (mtt_l2_virt) free_pages((unsigned long)mtt_l2_virt, 0);
    
    printk(KERN_INFO "[%s] Unloaded.\n", MODULE_NAME);
}

module_init(mtt_driver_init);
module_exit(mtt_driver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("TraeAI");
MODULE_DESCRIPTION("Driver to enable MTT in gem5 RISC-V");
