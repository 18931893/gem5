/*
 * Copyright (c) 2013 ARM Limited
 * Copyright (c) 2014-2015 Sven Karlsson
 * Copyright (c) 2019 Yifei Liu
 * Copyright (c) 2020 Barkhausen Institut
 * Copyright (c) 2021 StreamComputing Corp
 * Copyright (c) 2025 University of Athens
 * All rights reserved
 *
 * The license below extends only to copyright in the software and shall
 * not be construed as granting a license to any other intellectual
 * property including but not limited to intellectual property relating
 * to a hardware implementation of the functionality of the software
 * licensed hereunder.  You may use the software subject to the license
 * terms below provided that you ensure that this notice is replicated
 * unmodified and in its entirety in all distributions of the software,
 * modified or unmodified, in source code or in binary form.
 *
 * Copyright (c) 2016 RISC-V Foundation
 * Copyright (c) 2016 The University of Virginia
 * Copyright (c) 2024 University of Rostock
 * All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions are
 * met: redistributions of source code must retain the above copyright
 * notice, this list of conditions and the following disclaimer;
 * redistributions in binary form must reproduce the above copyright
 * notice, this list of conditions and the following disclaimer in the
 * documentation and/or other materials provided with the distribution;
 * neither the name of the copyright holders nor the names of its
 * contributors may be used to endorse or promote products derived from
 * this software without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
 * A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
 * OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
 * SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
 * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
 * DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
 * THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
 * (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
 * OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#ifndef __ARCH_RISCV_REGS_MISC_HH__
#define __ARCH_RISCV_REGS_MISC_HH__

#include <cstdint>
#include <string>
#include <unordered_map>

#include "arch/generic/vec_pred_reg.hh"
#include "arch/generic/vec_reg.hh"
#include "arch/riscv/fault_codes.hh"
#include "arch/riscv/types.hh"
#include "base/bitunion.hh"
#include "base/types.hh"
#include "cpu/reg_class.hh"
#include "debug/MiscRegs.hh"
#include "enums/RiscvType.hh"
#include "enums/PrivilegeModeSet.hh"

namespace gem5
{

namespace RiscvISA
{

// using namespace enums;

enum MiscRegIndex
{
    MISCREG_PRV = 0,
    MISCREG_ISA,
    MISCREG_VENDORID,
    MISCREG_ARCHID,
    MISCREG_IMPID,
    MISCREG_HARTID,
    MISCREG_STATUS,
    MISCREG_IP,
    MISCREG_IE,
    MISCREG_CYCLE,
    MISCREG_TIME,
    MISCREG_INSTRET,
    MISCREG_HPMCOUNTER03,
    MISCREG_HPMCOUNTER04,
    MISCREG_HPMCOUNTER05,
    MISCREG_HPMCOUNTER06,
    MISCREG_HPMCOUNTER07,
    MISCREG_HPMCOUNTER08,
    MISCREG_HPMCOUNTER09,
    MISCREG_HPMCOUNTER10,
    MISCREG_HPMCOUNTER11,
    MISCREG_HPMCOUNTER12,
    MISCREG_HPMCOUNTER13,
    MISCREG_HPMCOUNTER14,
    MISCREG_HPMCOUNTER15,
    MISCREG_HPMCOUNTER16,
    MISCREG_HPMCOUNTER17,
    MISCREG_HPMCOUNTER18,
    MISCREG_HPMCOUNTER19,
    MISCREG_HPMCOUNTER20,
    MISCREG_HPMCOUNTER21,
    MISCREG_HPMCOUNTER22,
    MISCREG_HPMCOUNTER23,
    MISCREG_HPMCOUNTER24,
    MISCREG_HPMCOUNTER25,
    MISCREG_HPMCOUNTER26,
    MISCREG_HPMCOUNTER27,
    MISCREG_HPMCOUNTER28,
    MISCREG_HPMCOUNTER29,
    MISCREG_HPMCOUNTER30,
    MISCREG_HPMCOUNTER31,
    MISCREG_HPMEVENT03,
    MISCREG_HPMEVENT04,
    MISCREG_HPMEVENT05,
    MISCREG_HPMEVENT06,
    MISCREG_HPMEVENT07,
    MISCREG_HPMEVENT08,
    MISCREG_HPMEVENT09,
    MISCREG_HPMEVENT10,
    MISCREG_HPMEVENT11,
    MISCREG_HPMEVENT12,
    MISCREG_HPMEVENT13,
    MISCREG_HPMEVENT14,
    MISCREG_HPMEVENT15,
    MISCREG_HPMEVENT16,
    MISCREG_HPMEVENT17,
    MISCREG_HPMEVENT18,
    MISCREG_HPMEVENT19,
    MISCREG_HPMEVENT20,
    MISCREG_HPMEVENT21,
    MISCREG_HPMEVENT22,
    MISCREG_HPMEVENT23,
    MISCREG_HPMEVENT24,
    MISCREG_HPMEVENT25,
    MISCREG_HPMEVENT26,
    MISCREG_HPMEVENT27,
    MISCREG_HPMEVENT28,
    MISCREG_HPMEVENT29,
    MISCREG_HPMEVENT30,
    MISCREG_HPMEVENT31,
    MISCREG_TSELECT,
    MISCREG_TDATA1,
    MISCREG_TDATA2,
    MISCREG_TDATA3,
    MISCREG_DCSR,
    MISCREG_DPC,
    MISCREG_DSCRATCH,

    MISCREG_MEDELEG,
    MISCREG_MIDELEG,
    MISCREG_MTVEC,
    MISCREG_MCOUNTEREN,
    MISCREG_MSCRATCH,
    MISCREG_MEPC,
    MISCREG_MCAUSE,
    MISCREG_MTVAL,
    MISCREG_PMPCFG0,
    MISCREG_PMPCFG1,     // pmpcfg1 is rv32 only
    MISCREG_PMPCFG2,
    MISCREG_PMPCFG3,     // pmpcfg3 is rv32 only
    MISCREG_PMPADDR00,
    MISCREG_PMPADDR01,
    MISCREG_PMPADDR02,
    MISCREG_PMPADDR03,
    MISCREG_PMPADDR04,
    MISCREG_PMPADDR05,
    MISCREG_PMPADDR06,
    MISCREG_PMPADDR07,
    MISCREG_PMPADDR08,
    MISCREG_PMPADDR09,
    MISCREG_PMPADDR10,
    MISCREG_PMPADDR11,
    MISCREG_PMPADDR12,
    MISCREG_PMPADDR13,
    MISCREG_PMPADDR14,
    MISCREG_PMPADDR15,

    MISCREG_RESERVED01, // MISCREG_SEDELEG,
    MISCREG_RESERVED02, // MISCREG_SIDELEG,
    MISCREG_STVEC,
    MISCREG_SCOUNTEREN,
    MISCREG_SSCRATCH,
    MISCREG_SEPC,
    MISCREG_SCAUSE,
    MISCREG_STVAL,
    MISCREG_SATP,
    MISCREG_SENVCFG,

    MISCREG_RESERVED03, // MISCREG_UTVEC,
    MISCREG_RESERVED04, // MISCREG_USCRATCH,
    MISCREG_RESERVED05, // MISCREG_UEPC,
    MISCREG_RESERVED06, // MISCREG_UCAUSE,
    MISCREG_RESERVED07, // MISCREG_UTVAL,
    MISCREG_FFLAGS,
    MISCREG_FRM,

    MISCREG_VSTART,
    MISCREG_VXSAT,
    MISCREG_VXRM,
    MISCREG_VCSR,
    MISCREG_VL,
    MISCREG_VTYPE,
    MISCREG_VLENB,

    // H-extension registers (RV64)

    MISCREG_HVIP, // vssi bit is alias for mip.vssi

    MISCREG_MTINST,
    MISCREG_MTVAL2,

    MISCREG_HSTATUS,
    MISCREG_HEDELEG,
    MISCREG_HIDELEG,
    MISCREG_HCOUNTEREN,
    MISCREG_HGEIE,
    MISCREG_HTVAL,
    MISCREG_HTINST,
    MISCREG_HGEIP,

    MISCREG_HENVCFG,
    MISCREG_HGATP,
    MISCREG_HCONTEXT,
    MISCREG_HTIMEDELTA,

    MISCREG_VSSTATUS,
    MISCREG_VSTVEC,
    MISCREG_VSSCRATCH,
    MISCREG_VSEPC,
    MISCREG_VSCAUSE,
    MISCREG_VSTVAL,
    MISCREG_VSATP,

    // This register stores the V-bit.
    // It is not mandated by the specification,
    // however it is useful for the implementation.
    MISCREG_VIRT,

    // H-extension registers end here

    // These registers are not in the standard, hence does not exist in the
    // CSRData map. These are mainly used to provide a minimal implementation
    // for non-maskable-interrupt in our simple cpu.
    // non-maskable-interrupt-vector-base-address: NMI version of xTVEC
    MISCREG_NMIVEC,
    // non-maskable-interrupt-enable: NMI version of xIE
    MISCREG_NMIE,
    // non-maskable-interrupt-pending: NMI version of xIP
    MISCREG_NMIP,

    // Resumable Non-Maskable Interrupts
    MISCREG_MNSCRATCH,
    MISCREG_MNEPC,
    MISCREG_MNCAUSE,
    MISCREG_MNSTATUS,

    // the following MicsRegIndex are RV32 only
    MISCREG_MSTATUSH,

    MISCREG_CYCLEH,
    MISCREG_TIMEH,
    MISCREG_INSTRETH,
    MISCREG_HPMCOUNTER03H,
    MISCREG_HPMCOUNTER04H,
    MISCREG_HPMCOUNTER05H,
    MISCREG_HPMCOUNTER06H,
    MISCREG_HPMCOUNTER07H,
    MISCREG_HPMCOUNTER08H,
    MISCREG_HPMCOUNTER09H,
    MISCREG_HPMCOUNTER10H,
    MISCREG_HPMCOUNTER11H,
    MISCREG_HPMCOUNTER12H,
    MISCREG_HPMCOUNTER13H,
    MISCREG_HPMCOUNTER14H,
    MISCREG_HPMCOUNTER15H,
    MISCREG_HPMCOUNTER16H,
    MISCREG_HPMCOUNTER17H,
    MISCREG_HPMCOUNTER18H,
    MISCREG_HPMCOUNTER19H,
    MISCREG_HPMCOUNTER20H,
    MISCREG_HPMCOUNTER21H,
    MISCREG_HPMCOUNTER22H,
    MISCREG_HPMCOUNTER23H,
    MISCREG_HPMCOUNTER24H,
    MISCREG_HPMCOUNTER25H,
    MISCREG_HPMCOUNTER26H,
    MISCREG_HPMCOUNTER27H,
    MISCREG_HPMCOUNTER28H,
    MISCREG_HPMCOUNTER29H,
    MISCREG_HPMCOUNTER30H,
    MISCREG_HPMCOUNTER31H,
    MISCREG_JVT,
    MISCREG_MTTP,

    NUM_PHYS_MISCREGS,
    MISCREG_FFLAGS_EXE = NUM_PHYS_MISCREGS,

    NUM_MISCREGS
};

inline constexpr RegClass miscRegClass(MiscRegClass, MiscRegClassName,
        NUM_MISCREGS, debug::MiscRegs);

enum CSRIndex
{
    CSR_FFLAGS = 0x001,
    CSR_FRM = 0x002,
    CSR_FCSR = 0x003,
    CSR_CYCLE = 0xC00,
    CSR_TIME = 0xC01,
    CSR_INSTRET = 0xC02,
    CSR_HPMCOUNTER03 = 0xC03,
    CSR_HPMCOUNTER04 = 0xC04,
    CSR_HPMCOUNTER05 = 0xC05,
    CSR_HPMCOUNTER06 = 0xC06,
    CSR_HPMCOUNTER07 = 0xC07,
    CSR_HPMCOUNTER08 = 0xC08,
    CSR_HPMCOUNTER09 = 0xC09,
    CSR_HPMCOUNTER10 = 0xC0A,
    CSR_HPMCOUNTER11 = 0xC0B,
    CSR_HPMCOUNTER12 = 0xC0C,
    CSR_HPMCOUNTER13 = 0xC0D,
    CSR_HPMCOUNTER14 = 0xC0E,
    CSR_HPMCOUNTER15 = 0xC0F,
    CSR_HPMCOUNTER16 = 0xC10,
    CSR_HPMCOUNTER17 = 0xC11,
    CSR_HPMCOUNTER18 = 0xC12,
    CSR_HPMCOUNTER19 = 0xC13,
    CSR_HPMCOUNTER20 = 0xC14,
    CSR_HPMCOUNTER21 = 0xC15,
    CSR_HPMCOUNTER22 = 0xC16,
    CSR_HPMCOUNTER23 = 0xC17,
    CSR_HPMCOUNTER24 = 0xC18,
    CSR_HPMCOUNTER25 = 0xC19,
    CSR_HPMCOUNTER26 = 0xC1A,
    CSR_HPMCOUNTER27 = 0xC1B,
    CSR_HPMCOUNTER28 = 0xC1C,
    CSR_HPMCOUNTER29 = 0xC1D,
    CSR_HPMCOUNTER30 = 0xC1E,
    CSR_HPMCOUNTER31 = 0xC1F,

    // rv32 only csr register begin
    CSR_CYCLEH = 0xC80,
    CSR_TIMEH = 0xC81,
    CSR_INSTRETH = 0xC82,
    CSR_HPMCOUNTER03H = 0xC83,
    CSR_HPMCOUNTER04H = 0xC84,
    CSR_HPMCOUNTER05H = 0xC85,
    CSR_HPMCOUNTER06H = 0xC86,
    CSR_HPMCOUNTER07H = 0xC87,
    CSR_HPMCOUNTER08H = 0xC88,
    CSR_HPMCOUNTER09H = 0xC89,
    CSR_HPMCOUNTER10H = 0xC8A,
    CSR_HPMCOUNTER11H = 0xC8B,
    CSR_HPMCOUNTER12H = 0xC8C,
    CSR_HPMCOUNTER13H = 0xC8D,
    CSR_HPMCOUNTER14H = 0xC8E,
    CSR_HPMCOUNTER15H = 0xC8F,
    CSR_HPMCOUNTER16H = 0xC90,
    CSR_HPMCOUNTER17H = 0xC91,
    CSR_HPMCOUNTER18H = 0xC92,
    CSR_HPMCOUNTER19H = 0xC93,
    CSR_HPMCOUNTER20H = 0xC94,
    CSR_HPMCOUNTER21H = 0xC95,
    CSR_HPMCOUNTER22H = 0xC96,
    CSR_HPMCOUNTER23H = 0xC97,
    CSR_HPMCOUNTER24H = 0xC98,
    CSR_HPMCOUNTER25H = 0xC99,
    CSR_HPMCOUNTER26H = 0xC9A,
    CSR_HPMCOUNTER27H = 0xC9B,
    CSR_HPMCOUNTER28H = 0xC9C,
    CSR_HPMCOUNTER29H = 0xC9D,
    CSR_HPMCOUNTER30H = 0xC9E,
    CSR_HPMCOUNTER31H = 0xC9F,
    // rv32 only csr register end

    CSR_SSTATUS = 0x100,
    CSR_SIE = 0x104,
    CSR_STVEC = 0x105,
    CSR_SCOUNTEREN = 0x106,
    CSR_SSCRATCH = 0x140,
    CSR_SEPC = 0x141,
    CSR_SCAUSE = 0x142,
    CSR_STVAL = 0x143,
    CSR_SIP = 0x144,
    CSR_SATP = 0x180,
    CSR_SENVCFG = 0x10A, // 20240411 RISCV spec, volume 2

    CSR_MVENDORID = 0xF11,
    CSR_MARCHID = 0xF12,
    CSR_MIMPID = 0xF13,
    CSR_MHARTID = 0xF14,
    CSR_MSTATUS = 0x300,
    CSR_MISA = 0x301,
    CSR_MEDELEG = 0x302,
    CSR_MIDELEG = 0x303,
    CSR_MIE = 0x304,
    CSR_MTVEC = 0x305,
    CSR_MCOUNTEREN = 0x306,
    CSR_MSTATUSH = 0x310, // rv32 only
    CSR_MSCRATCH = 0x340,
    CSR_MEPC = 0x341,
    CSR_MCAUSE = 0x342,
    CSR_MTVAL = 0x343,
    CSR_MIP = 0x344,
    CSR_PMPCFG0 = 0x3A0,
    CSR_PMPCFG1 = 0x3A1, // pmpcfg1 rv32 only
    CSR_PMPCFG2 = 0x3A2,
    CSR_PMPCFG3 = 0x3A3,// pmpcfg3 rv32 only
    CSR_PMPADDR00 = 0x3B0,
    CSR_PMPADDR01 = 0x3B1,
    CSR_PMPADDR02 = 0x3B2,
    CSR_PMPADDR03 = 0x3B3,
    CSR_PMPADDR04 = 0x3B4,
    CSR_PMPADDR05 = 0x3B5,
    CSR_PMPADDR06 = 0x3B6,
    CSR_PMPADDR07 = 0x3B7,
    CSR_PMPADDR08 = 0x3B8,
    CSR_PMPADDR09 = 0x3B9,
    CSR_PMPADDR10 = 0x3BA,
    CSR_PMPADDR11 = 0x3BB,
    CSR_PMPADDR12 = 0x3BC,
    CSR_PMPADDR13 = 0x3BD,
    CSR_PMPADDR14 = 0x3BE,
    CSR_PMPADDR15 = 0x3BF,
    CSR_MCYCLE = 0xB00,
    CSR_MINSTRET = 0xB02,
    CSR_MHPMCOUNTER03 = 0xB03,
    CSR_MHPMCOUNTER04 = 0xB04,
    CSR_MHPMCOUNTER05 = 0xB05,
    CSR_MHPMCOUNTER06 = 0xB06,
    CSR_MHPMCOUNTER07 = 0xB07,
    CSR_MHPMCOUNTER08 = 0xB08,
    CSR_MHPMCOUNTER09 = 0xB09,
    CSR_MHPMCOUNTER10 = 0xB0A,
    CSR_MHPMCOUNTER11 = 0xB0B,
    CSR_MHPMCOUNTER12 = 0xB0C,
    CSR_MHPMCOUNTER13 = 0xB0D,
    CSR_MHPMCOUNTER14 = 0xB0E,
    CSR_MHPMCOUNTER15 = 0xB0F,
    CSR_MHPMCOUNTER16 = 0xB10,
    CSR_MHPMCOUNTER17 = 0xB11,
    CSR_MHPMCOUNTER18 = 0xB12,
    CSR_MHPMCOUNTER19 = 0xB13,
    CSR_MHPMCOUNTER20 = 0xB14,
    CSR_MHPMCOUNTER21 = 0xB15,
    CSR_MHPMCOUNTER22 = 0xB16,
    CSR_MHPMCOUNTER23 = 0xB17,
    CSR_MHPMCOUNTER24 = 0xB18,
    CSR_MHPMCOUNTER25 = 0xB19,
    CSR_MHPMCOUNTER26 = 0xB1A,
    CSR_MHPMCOUNTER27 = 0xB1B,
    CSR_MHPMCOUNTER28 = 0xB1C,
    CSR_MHPMCOUNTER29 = 0xB1D,
    CSR_MHPMCOUNTER30 = 0xB1E,
    CSR_MHPMCOUNTER31 = 0xB1F,

    CSR_TSELECT = 0x7A0,
    CSR_TDATA1 = 0x7A1,
    CSR_TDATA2 = 0x7A2,
    CSR_TDATA3 = 0x7A3,
    CSR_DCSR = 0x7B0,
    CSR_DPC = 0x7B1,
    CSR_DSCRATCH = 0x7B2,

    CSR_VSTART       = 0x008,
    CSR_VXSAT        = 0x009,
    CSR_VXRM         = 0x00A,
    CSR_VCSR         = 0x00F,
    CSR_VL           = 0xC20,
    CSR_VTYPE        = 0xC21,
    CSR_VLENB        = 0xC22,

    CSR_MNSCRATCH    = 0x740,
    CSR_MNEPC        = 0x741,
    CSR_MNCAUSE      = 0x742,
    CSR_MNSTATUS     = 0x744,

    CSR_JVT          = 0x017,
    
    CSR_MTTP         = 0x181, 

    CSR_MTINST       = 0x34A,
    CSR_MTVAL2       = 0x34B,
    CSR_HSTATUS      = 0x600,
    CSR_HEDELEG      = 0x602,
    CSR_HIDELEG      = 0x603,
    CSR_HIE          = 0x604,
    CSR_HCOUNTEREN   = 0x606,
    CSR_HGEIE        = 0x607,
    CSR_HTVAL        = 0x643,
    CSR_HIP          = 0x644,
    CSR_HVIP         = 0x645,
    CSR_HTINST       = 0x64A,
    CSR_HGEIP        = 0xE12,
    CSR_HENVCFG      = 0x60A,
    CSR_HGATP        = 0x680,
    CSR_HCONTEXT     = 0x6A8,
    CSR_HTIMEDELTA   = 0x605,
    CSR_VSSTATUS     = 0x200,
    CSR_VSIE         = 0x204,
    CSR_VSTVEC       = 0x205,
    CSR_VSSCRATCH    = 0x240,
    CSR_VSEPC        = 0x241,
    CSR_VSCAUSE      = 0x242,
    CSR_VSTVAL       = 0x243,
    CSR_VSIP         = 0x244,
    CSR_VSATP        = 0x280,
};

struct CSRMetadata {
    std::string name;
    MiscRegIndex physIndex;
    uint64_t rvTypes; // was typeMask
    uint64_t isaExts; // was isaMask
    bool requireSmrnmi = false; // added
};

constexpr uint64_t rvTypeFlags(enums::RiscvType type) {
    return (1ULL << type);
}

constexpr uint64_t isaExtsFlags(char ext) {
    return (1ULL << (ext - 'a'));
}

const std::unordered_map<int, CSRMetadata> CSRData = {
    {CSR_FFLAGS, {"fflags", MISCREG_FFLAGS, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('f')}},
    {CSR_FRM, {"frm", MISCREG_FRM, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('f')}},
    {CSR_FCSR, {"fcsr", MISCREG_FFLAGS, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('f')}},
    {CSR_CYCLE, {"cycle", MISCREG_CYCLE, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_TIME, {"time", MISCREG_TIME, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_INSTRET, {"instret", MISCREG_INSTRET, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    // TODO: Add HPMCOUNTERs if needed, skipping for brevity as they are many
    {CSR_SSTATUS, {"sstatus", MISCREG_STATUS, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_SIE, {"sie", MISCREG_IE, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_STVEC, {"stvec", MISCREG_STVEC, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_SCOUNTEREN, {"scounteren", MISCREG_SCOUNTEREN, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},

    {CSR_SEPC, {"sepc", MISCREG_SEPC, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_SCAUSE, {"scause", MISCREG_SCAUSE, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_STVAL, {"stval", MISCREG_STVAL, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_SIP, {"sip", MISCREG_IP, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_SATP, {"satp", MISCREG_SATP, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_SENVCFG, {"senvcfg", MISCREG_SENVCFG, rvTypeFlags(enums::RV64), 0}},
    {CSR_MVENDORID, {"mvendorid", MISCREG_VENDORID, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MARCHID, {"marchid", MISCREG_ARCHID, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MIMPID, {"mimpid", MISCREG_IMPID, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MHARTID, {"mhartid", MISCREG_HARTID, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MSTATUS, {"mstatus", MISCREG_STATUS, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MISA, {"misa", MISCREG_ISA, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MEDELEG, {"medeleg", MISCREG_MEDELEG, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MIDELEG, {"mideleg", MISCREG_MIDELEG, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MIE, {"mie", MISCREG_IE, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MTVEC, {"mtvec", MISCREG_MTVEC, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MCOUNTEREN, {"mcounteren", MISCREG_MCOUNTEREN, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MSTATUSH, {"mstatush", MISCREG_MSTATUSH, rvTypeFlags(enums::RV32), 0}},
    {CSR_MSCRATCH, {"mscratch", MISCREG_MSCRATCH, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MEPC, {"mepc", MISCREG_MEPC, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MCAUSE, {"mcause", MISCREG_MCAUSE, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MTVAL, {"mtval", MISCREG_MTVAL, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MIP, {"mip", MISCREG_IP, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_PMPCFG0, {"pmpcfg0", MISCREG_PMPCFG0, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_PMPCFG1, {"pmpcfg1", MISCREG_PMPCFG1, rvTypeFlags(enums::RV32), 0}},
    {CSR_PMPCFG2, {"pmpcfg2", MISCREG_PMPCFG2, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_PMPCFG3, {"pmpcfg3", MISCREG_PMPCFG3, rvTypeFlags(enums::RV32), 0}},
    {CSR_MCYCLE, {"mcycle", MISCREG_CYCLE, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MINSTRET, {"minstret", MISCREG_INSTRET, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    
    {CSR_VSTART, {"vstart", MISCREG_VSTART, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('v')}},
    {CSR_VXSAT, {"vxsat", MISCREG_VXSAT, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('v')}},
    {CSR_VXRM, {"vxrm", MISCREG_VXRM, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('v')}},
    {CSR_VCSR, {"vcsr", MISCREG_VCSR, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('v')}},
    {CSR_VL, {"vl", MISCREG_VL, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('v')}},
    {CSR_VTYPE, {"vtype", MISCREG_VTYPE, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('v')}},
    {CSR_VLENB, {"vlenb", MISCREG_VLENB, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), isaExtsFlags('v')}},
    
    {CSR_MTTP, {"mttp", MISCREG_MTTP, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    // Custom CSR for MTT access in S-mode (0x555 = Supervisor RW)
    {0x555, {"mttp_alias", MISCREG_MTTP, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_SSCRATCH, {"sscratch", MISCREG_SSCRATCH, rvTypeFlags(enums::RV32)|rvTypeFlags(enums::RV64), 0}},
    {CSR_MTINST, {"mtinst", MISCREG_MTINST, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_MTVAL2, {"mtval2", MISCREG_MTVAL2, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HSTATUS, {"hstatus", MISCREG_HSTATUS, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HEDELEG, {"hedeleg", MISCREG_HEDELEG, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HIDELEG, {"hideleg", MISCREG_HIDELEG, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HIE, {"hie", MISCREG_IE, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HCOUNTEREN, {"hcounteren", MISCREG_HCOUNTEREN, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HGEIE, {"hgeie", MISCREG_HGEIE, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HTVAL, {"htval", MISCREG_HTVAL, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HIP, {"hip", MISCREG_IP, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HVIP, {"hvip", MISCREG_HVIP, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HTINST, {"htinst", MISCREG_HTINST, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HGEIP, {"hgeip", MISCREG_HGEIP, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HENVCFG, {"henvcfg", MISCREG_HENVCFG, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HGATP, {"hgatp", MISCREG_HGATP, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HCONTEXT, {"hcontext", MISCREG_HCONTEXT, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_HTIMEDELTA, {"htimedelta", MISCREG_HTIMEDELTA, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_VSSTATUS, {"vsstatus", MISCREG_VSSTATUS, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_VSIE, {"vsie", MISCREG_IE, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_VSTVEC, {"vstvec", MISCREG_VSTVEC, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_VSSCRATCH, {"vsscratch", MISCREG_VSSCRATCH, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_VSEPC, {"vsepc", MISCREG_VSEPC, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_VSCAUSE, {"vscause", MISCREG_VSCAUSE, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_VSTVAL, {"vstval", MISCREG_VSTVAL, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_VSIP, {"vsip", MISCREG_IP, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
    {CSR_VSATP, {"vsatp", MISCREG_VSATP, rvTypeFlags(enums::RV64), isaExtsFlags('h')}},
};

BitUnion64(STATUS)
    Bitfield<63> rv64_sd;
    Bitfield<39> mpv; // H-extension
    Bitfield<38> gva; // H-extension
    Bitfield<37> mbe;
    Bitfield<36> sbe;
    Bitfield<35, 34> sxl;
    Bitfield<33, 32> uxl;
    Bitfield<31> rv32_sd;
    Bitfield<22> tsr;
    Bitfield<21> tw;
    Bitfield<20> tvm;
    Bitfield<19> mxr;
    Bitfield<18> sum;
    Bitfield<17> mprv;
    Bitfield<16, 15> xs;
    Bitfield<14, 13> fs;
    Bitfield<12, 11> mpp;
    Bitfield<10, 9> vs;
    Bitfield<8> spp;
    Bitfield<7> mpie;
    Bitfield<6> ube;
    Bitfield<5> spie;
    Bitfield<3> mie;
    Bitfield<1> sie;
EndBitUnion(STATUS)


// H-extension
BitUnion64(HSTATUS)
    Bitfield<33, 32> vsxl;
    Bitfield<22> vtsr;
    Bitfield<21> vtw;
    Bitfield<20> vtvm;
    Bitfield<17, 12> vgein;
    Bitfield<9> hu;
    Bitfield<8> spvp;
    Bitfield<7> spv;
    Bitfield<6> gva;
    Bitfield<5> vsbe;
EndBitUnion(HSTATUS)


/**
 * These fields are specified in the RISC-V Instruction Set Manual.
 * Resumable Non-Maskable Interrupts. The main register that
 * uses these fields is the MNSTATUS register
 */
BitUnion64(NSTATUS)
    Bitfield<12, 11> mnpp;
    Bitfield<7> mnv;
    Bitfield<3> nmie;
EndBitUnion(NSTATUS)

/**
 * These fields are specified in the RISC-V Instruction Set Manual, Volume II,
 * v1.10, v1.11 and v1.12 in Figure 3.1, accessible at www.riscv.org.
 * The register is used to control instruction extensions.
 */
BitUnion64(MISA)
    Bitfield<63, 62> rv64_mxl;
    Bitfield<31, 30> rv32_mxl;
    Bitfield<23> rvx;
    Bitfield<21> rvv;
    Bitfield<20> rvu;
    Bitfield<19> rvt;
    Bitfield<18> rvs;
    Bitfield<16> rvq;
    Bitfield<15> rvp;
    Bitfield<13> rvn;
    Bitfield<12> rvm;
    Bitfield<11> rvl;
    Bitfield<10> rvk;
    Bitfield<9> rvj;
    Bitfield<8> rvi;
    Bitfield<7> rvh;
    Bitfield<6> rvg;
    Bitfield<5> rvf;
    Bitfield<4> rve;
    Bitfield<3> rvd;
    Bitfield<2> rvc;
    Bitfield<1> rvb;
    Bitfield<0> rva;
EndBitUnion(MISA)

/**
 * These fields are specified in the RISC-V Instruction Set Manual, Volume II,
 * v1.10 in Figures 3.11 and 3.12, accessible at www.riscv.org. Both the MIP
 * and MIE registers have the same fields, so accesses to either should use
 * this bit union.
 */
BitUnion64(INTERRUPT)
    Bitfield<63,16> local;
    Bitfield<12> sgei; // H-extension
    Bitfield<11> mei;
    Bitfield<10> vsei; // H-extension
    Bitfield<9> sei;
    Bitfield<7> mti;
    Bitfield<6> vsti;  // H-extension
    Bitfield<5> sti;
    Bitfield<3> msi;
    Bitfield<2> vssi;  // H-extension
    Bitfield<1> ssi;
EndBitUnion(INTERRUPT)


// From the RISCV specification version 20240411, volume 2,
// section 10.1.10, page 98
BitUnion64(SENVCFG)
    Bitfield<63,34> wpri_1;
    Bitfield<33,32> pmm;
    Bitfield<31,8> wpri_2;
    Bitfield<7> cbze;
    Bitfield<6> cbcfe;
    Bitfield<5,4> cbie;
    Bitfield<3,1> wpri_3;
    Bitfield<0> fiom;
EndBitUnion(SENVCFG)

BitUnion64(JVT)
    Bitfield<63,6> base;
    Bitfield<5,0> mode;
EndBitUnion(JVT)

BitUnion64(MTTP)
    Bitfield<63,60> mode;
    Bitfield<57,52> sdid;
    Bitfield<43,0> ppn;
EndBitUnion(MTTP)

const off_t MXL_OFFSETS[enums::Num_RiscvType] = {
    (sizeof(uint32_t) * 8 - 2), // RV32
    (sizeof(uint64_t) * 8 - 2), // RV64
};
const off_t MBE_OFFSET[enums::Num_RiscvType] = {
    5, // RV32
    37, // RV64
};
const off_t SBE_OFFSET[enums::Num_RiscvType] = {
    4, // RV32
    36, // RV64
};
const off_t SXL_OFFSET = 34;
const off_t VSXL_OFFSET = 32; // H-extension
const off_t UXL_OFFSET = 32;
const off_t FS_OFFSET = 13;
const off_t VS_OFFSET = 9;
const off_t FRM_OFFSET = 5;

const RegVal ISA_MXL_MASKS[enums::Num_RiscvType] = {
    3ULL << MXL_OFFSETS[enums::RV32], // RV32
    3ULL << MXL_OFFSETS[enums::RV64], // RV64
};
const RegVal ISA_EXT_MASK = mask(26);
const RegVal ISA_EXT_C_MASK = 1UL << ('c' - 'a');
const RegVal MISA_MASKS[enums::Num_RiscvType] = {
    ISA_MXL_MASKS[enums::RV32] | ISA_EXT_MASK, // RV32
    ISA_MXL_MASKS[enums::RV64] | ISA_EXT_MASK, // RV64
};


const RegVal STATUS_SD_MASKS[enums::Num_RiscvType] = {
    1ULL << ((sizeof(uint32_t) * 8) - 1), // RV32
    1ULL << ((sizeof(uint64_t) * 8) - 1), // RV64
};
const RegVal STATUS_MBE_MASK[enums::Num_RiscvType] = {
    1ULL << MBE_OFFSET[enums::RV32], // RV32
    1ULL << MBE_OFFSET[enums::RV64], // RV64
};
const RegVal STATUS_SBE_MASK[enums::Num_RiscvType] = {
    1ULL << SBE_OFFSET[enums::RV32], // RV32
    1ULL << SBE_OFFSET[enums::RV64], // RV64
};
// These first two offsets only work for RV64
const RegVal STATUS_MPV_MASK = 1LL << 39; // H-extension
const RegVal STATUS_GVA_MASK = 1LL << 38; // H-extension
const RegVal STATUS_SXL_MASK = 3ULL << SXL_OFFSET;
const RegVal STATUS_UXL_MASK = 3ULL << UXL_OFFSET;
const RegVal STATUS_TSR_MASK = 1ULL << 22;
const RegVal STATUS_TW_MASK = 1ULL << 21;
const RegVal STATUS_TVM_MASK = 1ULL << 20;
const RegVal STATUS_MXR_MASK = 1ULL << 19;
const RegVal STATUS_SUM_MASK = 1ULL << 18;
const RegVal STATUS_MPRV_MASK = 1ULL << 17;
const RegVal STATUS_XS_MASK = 3ULL << 15;
const RegVal STATUS_FS_MASK = 3ULL << FS_OFFSET;
const RegVal STATUS_MPP_MASK = 3ULL << 11;
const RegVal STATUS_VS_MASK = 3ULL << VS_OFFSET;
const RegVal STATUS_SPP_MASK = 1ULL << 8;
const RegVal STATUS_MPIE_MASK = 1ULL << 7;
const RegVal STATUS_UBE_MASK = 1ULL << 6;
const RegVal STATUS_SPIE_MASK = 1ULL << 5;
const RegVal STATUS_MIE_MASK = 1ULL << 3;
const RegVal STATUS_SIE_MASK = 1ULL << 1;

// H-extension
const RegVal HSTATUS_VSXL_MASK = 3ULL << VSXL_OFFSET;
const RegVal HSTATUS_VTSR_MASK = 1ULL << 22;
const RegVal HSTATUS_VTW_MASK = 1ULL << 21;
const RegVal HSTATUS_VTVM_MASK = 1ULL << 20;
const RegVal HSTATUS_VGEIN_MASK = 63ULL << 12;
const RegVal HSTATUS_HU_MASK = 1ULL << 9;
const RegVal HSTATUS_SPVP_MASK = 1ULL << 8;
const RegVal HSTATUS_SPV_MASK = 1ULL << 7;
const RegVal HSTATUS_GVA_MASK = 1LL << 6;
const RegVal HSTATUS_VSBE_MASK = 1ULL << 5;

// Added definitions for missing masks
const RegVal FFLAGS_MASK = 0x1F;
const RegVal FRM_MASK = 0x7;

const RegVal MSI_MASK = 1ULL << 3;
const RegVal STI_MASK = 1ULL << 5;
const RegVal MTI_MASK = 1ULL << 7;
const RegVal SEI_MASK = 1ULL << 9;
const RegVal MEI_MASK = 1ULL << 11;
const RegVal SSI_MASK = 1ULL << 1;
const RegVal VSSI_MASK = 1ULL << 2;
const RegVal VSTI_MASK = 1ULL << 6;
const RegVal VSEI_MASK = 1ULL << 10;
const RegVal SGEI_MASK = 1ULL << 12;

const RegVal MSTATUS_MASK_RV32 = 
    STATUS_SD_MASKS[enums::RV32] | STATUS_MBE_MASK[enums::RV32] | STATUS_SBE_MASK[enums::RV32] |
    STATUS_TSR_MASK | STATUS_TW_MASK | STATUS_TVM_MASK | STATUS_MXR_MASK |
    STATUS_SUM_MASK | STATUS_MPRV_MASK | STATUS_XS_MASK | STATUS_FS_MASK |
    STATUS_MPP_MASK | STATUS_VS_MASK | STATUS_SPP_MASK | STATUS_MPIE_MASK |
    STATUS_UBE_MASK | STATUS_SPIE_MASK | STATUS_MIE_MASK | STATUS_SIE_MASK;

const RegVal MSTATUS_MASK_RV64 = 
    STATUS_SD_MASKS[enums::RV64] | STATUS_MBE_MASK[enums::RV64] | STATUS_SBE_MASK[enums::RV64] |
    STATUS_MPV_MASK | STATUS_GVA_MASK | STATUS_SXL_MASK | STATUS_UXL_MASK |
    STATUS_TSR_MASK | STATUS_TW_MASK | STATUS_TVM_MASK | STATUS_MXR_MASK |
    STATUS_SUM_MASK | STATUS_MPRV_MASK | STATUS_XS_MASK | STATUS_FS_MASK |
    STATUS_MPP_MASK | STATUS_VS_MASK | STATUS_SPP_MASK | STATUS_MPIE_MASK |
    STATUS_UBE_MASK | STATUS_SPIE_MASK | STATUS_MIE_MASK | STATUS_SIE_MASK;

const RegVal HS_INTERRUPTS = VSSI_MASK | VSTI_MASK | VSEI_MASK | SGEI_MASK;

const RegVal MI_MASK[enums::Num_PrivilegeModeSet] = {
    MSI_MASK | MTI_MASK | MEI_MASK, // M
    MSI_MASK | MTI_MASK | MEI_MASK, // MU
    MSI_MASK | MTI_MASK | MEI_MASK | SSI_MASK | STI_MASK | SEI_MASK, // MSU
    MSI_MASK | MTI_MASK | MEI_MASK | SSI_MASK | STI_MASK | SEI_MASK | HS_INTERRUPTS // MHSU
};

const RegVal MIDELEG_MASK[enums::Num_PrivilegeModeSet] = {
    0, // M
    0, // MU
    SSI_MASK | STI_MASK | SEI_MASK, // MSU
    SSI_MASK | STI_MASK | SEI_MASK // MHSU
};

const RegVal MEDELEG_MASK[enums::Num_PrivilegeModeSet] = {
    0, // M
    0, // MU
    DELEGABLE_EXCPS, // MSU
    DELEGABLE_EXCPS_WITH_RVH // MHSU
};

const RegVal SI_MASK[enums::Num_PrivilegeModeSet] = {
    0, // M
    0, // MU
    SSI_MASK | STI_MASK | SEI_MASK, // MSU
    SSI_MASK | STI_MASK | SEI_MASK // MHSU
};

const RegVal VSI_MASK[enums::Num_PrivilegeModeSet] = {
    0, // M
    0, // MU
    0, // MSU
    HS_INTERRUPTS // MHSU
};

const RegVal MSTATUSH_MASKS[enums::Num_PrivilegeModeSet] = {
    STATUS_MBE_MASK[enums::RV32] | STATUS_SBE_MASK[enums::RV32], // M
    STATUS_MBE_MASK[enums::RV32] | STATUS_SBE_MASK[enums::RV32], // MU
    STATUS_MBE_MASK[enums::RV32] | STATUS_SBE_MASK[enums::RV32], // MSU
    STATUS_MBE_MASK[enums::RV32] | STATUS_SBE_MASK[enums::RV32]  // MHSU
};

const RegVal SSTATUS_MASK_BASE =
    STATUS_UXL_MASK | STATUS_MXR_MASK | STATUS_SUM_MASK |
    STATUS_XS_MASK | STATUS_FS_MASK | STATUS_VS_MASK |
    STATUS_SPP_MASK | STATUS_SPIE_MASK | STATUS_UBE_MASK |
    STATUS_SIE_MASK;

const RegVal SSTATUS_MASKS[enums::Num_RiscvType][enums::Num_PrivilegeModeSet] = {
    { // RV32
        0, // M
        0, // MU
        SSTATUS_MASK_BASE | STATUS_SD_MASKS[enums::RV32], // MSU
        SSTATUS_MASK_BASE | STATUS_SD_MASKS[enums::RV32] // MHSU
    },
    { // RV64
        0, // M
        0, // MU
        SSTATUS_MASK_BASE | STATUS_SD_MASKS[enums::RV64], // MSU
        SSTATUS_MASK_BASE | STATUS_SD_MASKS[enums::RV64] // MHSU
    }
};

const RegVal HSTATUS_MASKS[enums::Num_RiscvType][enums::Num_PrivilegeModeSet] = {
    {0, 0, 0, 0}, // RV32
    { // RV64
        0, 0, 0,
        HSTATUS_VSXL_MASK | HSTATUS_VTSR_MASK | HSTATUS_VTW_MASK |
        HSTATUS_VTVM_MASK | HSTATUS_VGEIN_MASK | HSTATUS_HU_MASK |
        HSTATUS_SPVP_MASK | HSTATUS_SPV_MASK | HSTATUS_GVA_MASK |
        HSTATUS_VSBE_MASK
    }
};

// DELEGABLE_EXCPS and DELEGABLE_EXCPS_WITH_RVH are defined in fault_codes.hh

const RegVal CAUSE_INTERRUPT_MASKS[enums::Num_RiscvType] = {
    1ULL << 31, // RV32
    1ULL << 63  // RV64
};

const std::unordered_map<int, RegVal>
MSTATUS_MASKS[enums::Num_RiscvType][enums::Num_PrivilegeModeSet] = {
    { // RV32
        { // M
            {CSR_FFLAGS, FFLAGS_MASK},
            {CSR_FRM, FRM_MASK},
            {CSR_FCSR, FFLAGS_MASK | (FRM_MASK << FRM_OFFSET)},
            {CSR_SSTATUS, SSTATUS_MASKS[enums::RV32][enums::M]},
            {CSR_SIE, SI_MASK[enums::M]},
            {CSR_SIP, SI_MASK[enums::M]},
            {CSR_MSTATUS, MSTATUS_MASK_RV32},
            {CSR_MISA, MISA_MASKS[enums::RV32]},
            {CSR_MTTP, -1ULL},
            {CSR_MIE, MI_MASK[enums::M]},
            {CSR_MSTATUSH, MSTATUSH_MASKS[enums::M]},
            {CSR_MIP, MI_MASK[enums::M]},
        },
        { // MU
            {CSR_FFLAGS, FFLAGS_MASK},
            {CSR_FRM, FRM_MASK},
            {CSR_FCSR, FFLAGS_MASK | (FRM_MASK << FRM_OFFSET)},
            {CSR_SSTATUS, SSTATUS_MASKS[enums::RV32][enums::MU]},
            {CSR_SIE, SI_MASK[enums::MU]},
            {CSR_SIP, SI_MASK[enums::MU]},
            {CSR_MSTATUS, MSTATUS_MASK_RV32},
            {CSR_MISA, MISA_MASKS[enums::RV32]},
            {CSR_MTTP, -1ULL},
            {CSR_MIE, MI_MASK[enums::MU]},
            {CSR_MSTATUSH, MSTATUSH_MASKS[enums::MU]},
            {CSR_MIP, MI_MASK[enums::MU]},
        },
        { // MSU
            {CSR_FFLAGS, FFLAGS_MASK},
            {CSR_FRM, FRM_MASK},
            {CSR_FCSR, FFLAGS_MASK | (FRM_MASK << FRM_OFFSET)},
            {CSR_SSTATUS, SSTATUS_MASKS[enums::RV32][enums::MSU]},
            {CSR_SIE, SI_MASK[enums::MSU]},
            {CSR_SIP, SI_MASK[enums::MSU]},
            {CSR_MSTATUS, MSTATUS_MASK_RV32},
            {CSR_MISA, MISA_MASKS[enums::RV32]},
            {CSR_MTTP, -1ULL},
            {CSR_MIE, MI_MASK[enums::MSU]},
            {CSR_MSTATUSH, MSTATUSH_MASKS[enums::MSU]},
            {CSR_MIP, MI_MASK[enums::MSU]},
        },
        {}, // MHSU (Empty for RV32)
    },
    { // RV64
        { // M
            {CSR_FFLAGS, FFLAGS_MASK},
            {CSR_FRM, FRM_MASK},
            {CSR_FCSR, FFLAGS_MASK | (FRM_MASK << FRM_OFFSET)},
            {CSR_SSTATUS, SSTATUS_MASKS[enums::RV64][enums::M]},
            {CSR_SIE, SI_MASK[enums::M]},
            {CSR_SIP, SI_MASK[enums::M]},
            {CSR_MSTATUS, MSTATUS_MASK_RV64},
            {CSR_MISA, MISA_MASKS[enums::RV64]},
            {CSR_MTTP, -1ULL},
            {CSR_MIE, MI_MASK[enums::M]},
            {CSR_MIP, MI_MASK[enums::M]},
        },
        { // MU
            {CSR_FFLAGS, FFLAGS_MASK},
            {CSR_FRM, FRM_MASK},
            {CSR_FCSR, FFLAGS_MASK | (FRM_MASK << FRM_OFFSET)},
            {CSR_SSTATUS, SSTATUS_MASKS[enums::RV64][enums::MU]},
            {CSR_SIE, SI_MASK[enums::MU]},
            {CSR_SIP, SI_MASK[enums::MU]},
            {CSR_MSTATUS, MSTATUS_MASK_RV64},
            {CSR_MISA, MISA_MASKS[enums::RV64]},
            {CSR_MTTP, -1ULL},
            {CSR_MIE, MI_MASK[enums::MU]},
            {CSR_MIP, MI_MASK[enums::MU]},
        },
        { // MSU
            {CSR_FFLAGS, FFLAGS_MASK},
            {CSR_FRM, FRM_MASK},
            {CSR_FCSR, FFLAGS_MASK | (FRM_MASK << FRM_OFFSET)},
            {CSR_SSTATUS, SSTATUS_MASKS[enums::RV64][enums::MSU]},
            {CSR_SIE, SI_MASK[enums::MSU]},
            {CSR_SIP, SI_MASK[enums::MSU]},
            {CSR_MSTATUS, MSTATUS_MASK_RV64},
            {CSR_MISA, MISA_MASKS[enums::RV64]},
            {CSR_MTTP, -1ULL},
            {CSR_MIE, MI_MASK[enums::MSU]},
            {CSR_MIP, MI_MASK[enums::MSU]},
        },
        { // MHSU
            {CSR_FFLAGS, FFLAGS_MASK},
            {CSR_FRM, FRM_MASK},
            {CSR_FCSR, FFLAGS_MASK | (FRM_MASK << FRM_OFFSET)},
            {CSR_SSTATUS, SSTATUS_MASKS[enums::RV64][enums::MHSU]},
            {CSR_SIE, SI_MASK[enums::MHSU]},
            {CSR_SIP, SI_MASK[enums::MHSU]},
            {CSR_VSSTATUS, SSTATUS_MASKS[enums::RV64][enums::MHSU]},
            {CSR_VSIE, VSI_MASK[enums::MHSU]},
            {CSR_VSIP, VSI_MASK[enums::MHSU]},
            {CSR_HSTATUS, HSTATUS_MASKS[enums::RV64][enums::MHSU]},
            {CSR_HIE, HS_INTERRUPTS},
            {CSR_HIP, HS_INTERRUPTS},
            {CSR_HVIP, HS_INTERRUPTS & ~SGEI_MASK},
            {CSR_MSTATUS, MSTATUS_MASK_RV64},
            {CSR_MISA, MISA_MASKS[enums::RV64]},
            {CSR_MTTP, -1ULL},
            {CSR_MIE, MI_MASK[enums::MHSU]},
            {CSR_MIP, MI_MASK[enums::MHSU]},
        },
    },
};

static const auto &CSRMasks = MSTATUS_MASKS;

const std::unordered_map<int, RegVal>
CSRWriteMasks[enums::Num_RiscvType][enums::Num_PrivilegeModeSet] = {
    { // RV32
        {}, // M
        {}, // MU
        {}, // MSU
        {}, // MHSU
    },
    { // RV64
        { // M
            {CSR_MIDELEG, 0ULL},
            {CSR_MEDELEG, 0ULL},
            {CSR_MSTATUS,
                STATUS_XS_MASK | STATUS_FS_MASK | STATUS_VS_MASK |
                STATUS_MIE_MASK | STATUS_MPIE_MASK | STATUS_MPP_MASK |
                STATUS_TW_MASK  | STATUS_TVM_MASK
            },
            {CSR_MIP, 0ULL},
            {CSR_MIE,
                MSI_MASK | MTI_MASK | MEI_MASK
            },
        },
        { // MU
            {CSR_MIDELEG, 0ULL},
            {CSR_MEDELEG, 0ULL},
            {CSR_MSTATUS,
                STATUS_XS_MASK | STATUS_FS_MASK | STATUS_VS_MASK |
                STATUS_MIE_MASK | STATUS_MPIE_MASK | STATUS_MPP_MASK |
                STATUS_TW_MASK  | STATUS_TVM_MASK  |
                STATUS_MPRV_MASK // added for U
            },
            {CSR_MIP, 0ULL},
            {CSR_MIE,
                MSI_MASK | MTI_MASK | MEI_MASK
            },
        },
        { // MSU
            {CSR_MIDELEG, SSI_MASK | STI_MASK | SEI_MASK},
            {CSR_MEDELEG, DELEGABLE_EXCPS},
            {CSR_MSTATUS,
                STATUS_XS_MASK | STATUS_FS_MASK | STATUS_VS_MASK |
                STATUS_MIE_MASK | STATUS_MPIE_MASK | STATUS_MPP_MASK |
                STATUS_TW_MASK  | STATUS_TVM_MASK  |
                STATUS_MPRV_MASK | // added for U
                STATUS_TSR_MASK  | STATUS_SIE_MASK | STATUS_SPIE_MASK |
                STATUS_SPP_MASK  | STATUS_SUM_MASK | STATUS_MXR_MASK
                // added for S
            },
            {CSR_MIP,
                SEI_MASK | SSI_MASK | STI_MASK // added for S
            },
            {CSR_MIE,
                MSI_MASK | MTI_MASK | MEI_MASK |
                SSI_MASK | STI_MASK | SEI_MASK // added for S
            },
            {CSR_SSTATUS,
                STATUS_XS_MASK | STATUS_FS_MASK | STATUS_VS_MASK |
                STATUS_SIE_MASK | STATUS_SPIE_MASK | // no TSR here!
                STATUS_SPP_MASK  | STATUS_SUM_MASK | STATUS_MXR_MASK
                // added for S
            },
            {CSR_SIP,
                SSI_MASK // added for S
            },
            {CSR_SIE,
                SSI_MASK | STI_MASK | SEI_MASK // added for S
            },
            {CSR_MTTP, -1ULL},
        },
        { // MHSU
            {CSR_MIDELEG, SSI_MASK | STI_MASK | SEI_MASK},
            {CSR_MEDELEG, DELEGABLE_EXCPS_WITH_RVH},
            {CSR_MSTATUS,
                STATUS_XS_MASK | STATUS_FS_MASK | STATUS_VS_MASK |
                STATUS_MIE_MASK | STATUS_MPIE_MASK | STATUS_MPP_MASK |
                STATUS_TW_MASK  | STATUS_TVM_MASK  |
                STATUS_MPRV_MASK | // added for U
                STATUS_TSR_MASK  | STATUS_SIE_MASK | STATUS_SPIE_MASK |
                STATUS_SPP_MASK  | STATUS_SUM_MASK | STATUS_MXR_MASK |
                // added for S
                STATUS_GVA_MASK | STATUS_MPV_MASK // added for H
            },
            {CSR_MIP,
                SEI_MASK | SSI_MASK | STI_MASK | // added for S
                VSSI_MASK // added for H
            },
            {CSR_MIE,
                MSI_MASK | MTI_MASK | MEI_MASK |
                SSI_MASK | STI_MASK | SEI_MASK | // added for S
                HS_INTERRUPTS // added for H (multiple bits)
            },
            {CSR_SSTATUS,
                STATUS_XS_MASK | STATUS_FS_MASK | STATUS_VS_MASK |
                STATUS_SIE_MASK | STATUS_SPIE_MASK | // no TSR here!
                STATUS_SPP_MASK  | STATUS_SUM_MASK | STATUS_MXR_MASK
                // added for H
            },
            {CSR_VSIP,
                VSSI_MASK // added for H
            },
            {CSR_VSIE,
                HS_INTERRUPTS & ~SGEI_MASK // added for H
            },
            {CSR_MTTP, -1ULL},

        },
    },
};

} // namespace RiscvISA
} // namespace gem5

#endif // __ARCH_RISCV_REGS_MISC_HH__