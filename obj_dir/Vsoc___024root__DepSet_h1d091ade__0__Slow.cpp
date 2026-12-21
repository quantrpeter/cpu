// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsoc.h for the primary calling header

#include "Vsoc__pch.h"
#include "Vsoc___024root.h"

VL_ATTR_COLD void Vsoc___024root___eval_static(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_static\n"); );
}

VL_ATTR_COLD void Vsoc___024root___eval_initial(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_initial\n"); );
    // Body
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = vlSelf->clk;
}

VL_ATTR_COLD void Vsoc___024root___eval_final(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_final\n"); );
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsoc___024root___dump_triggers__stl(Vsoc___024root* vlSelf);
#endif  // VL_DEBUG
VL_ATTR_COLD bool Vsoc___024root___eval_phase__stl(Vsoc___024root* vlSelf);

VL_ATTR_COLD void Vsoc___024root___eval_settle(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_settle\n"); );
    // Init
    IData/*31:0*/ __VstlIterCount;
    CData/*0:0*/ __VstlContinue;
    // Body
    __VstlIterCount = 0U;
    vlSelf->__VstlFirstIteration = 1U;
    __VstlContinue = 1U;
    while (__VstlContinue) {
        if (VL_UNLIKELY((0x64U < __VstlIterCount))) {
#ifdef VL_DEBUG
            Vsoc___024root___dump_triggers__stl(vlSelf);
#endif
            VL_FATAL_MT("rtl/soc.v", 23, "", "Settle region did not converge.");
        }
        __VstlIterCount = ((IData)(1U) + __VstlIterCount);
        __VstlContinue = 0U;
        if (Vsoc___024root___eval_phase__stl(vlSelf)) {
            __VstlContinue = 1U;
        }
        vlSelf->__VstlFirstIteration = 0U;
    }
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsoc___024root___dump_triggers__stl(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___dump_triggers__stl\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VstlTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        VL_DBG_MSGF("         'stl' region trigger index 0 is active: Internal 'stl' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

extern const VlUnpacked<CData/*0:0*/, 4096> Vsoc__ConstPool__TABLE_hb7a70c8b_0;
extern const VlUnpacked<CData/*3:0*/, 8> Vsoc__ConstPool__TABLE_hed1b09a9_0;

VL_ATTR_COLD void Vsoc___024root___stl_sequent__TOP__0(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___stl_sequent__TOP__0\n"); );
    // Init
    IData/*31:0*/ soc__DOT__u_plic__DOT__rdata;
    soc__DOT__u_plic__DOT__rdata = 0;
    CData/*2:0*/ soc__DOT__u_uart__DOT__iir_cause;
    soc__DOT__u_uart__DOT__iir_cause = 0;
    CData/*0:0*/ soc__DOT__u_uart__DOT____VdfgTmp_hed8d8bb2__0;
    soc__DOT__u_uart__DOT____VdfgTmp_hed8d8bb2__0 = 0;
    QData/*63:0*/ soc__DOT__u_cpu__DOT__mul_uu;
    soc__DOT__u_cpu__DOT__mul_uu = 0;
    IData/*31:0*/ soc__DOT__u_cpu__DOT__mip_val;
    soc__DOT__u_cpu__DOT__mip_val = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT__csr_valid;
    soc__DOT__u_cpu__DOT__csr_valid = 0;
    IData/*31:0*/ soc__DOT__u_cpu__DOT__csr_wdata;
    soc__DOT__u_cpu__DOT__csr_wdata = 0;
    IData/*31:0*/ soc__DOT__u_cpu__DOT__csr_setmask;
    soc__DOT__u_cpu__DOT__csr_setmask = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT__csr_is_counter;
    soc__DOT__u_cpu__DOT__csr_is_counter = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT__csr_illegal;
    soc__DOT__u_cpu__DOT__csr_illegal = 0;
    IData/*31:0*/ soc__DOT__u_cpu__DOT__irq_masked;
    soc__DOT__u_cpu__DOT__irq_masked = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT__is_ecall;
    soc__DOT__u_cpu__DOT__is_ecall = 0;
    IData/*31:0*/ soc__DOT__u_cpu__DOT__amo_calc;
    soc__DOT__u_cpu__DOT__amo_calc = 0;
    QData/*63:0*/ soc__DOT__u_cpu__DOT__ld_comb;
    soc__DOT__u_cpu__DOT__ld_comb = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT____VdfgExtracted_hc83cd3d2__0;
    soc__DOT__u_cpu__DOT____VdfgExtracted_hc83cd3d2__0 = 0;
    IData/*31:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_hbd8214b6__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_hbd8214b6__0 = 0;
    IData/*31:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_hb2337b87__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_hb2337b87__0 = 0;
    CData/*4:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_h78d5e9a9__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_h78d5e9a9__0 = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_h83260073__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_h83260073__0 = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_h83122024__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_h83122024__0 = 0;
    QData/*63:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_hae737b47__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_hae737b47__0 = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_he6a7b9b8__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_he6a7b9b8__0 = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_hed817e06__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_hed817e06__0 = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_h92bae4f2__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_h92bae4f2__0 = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_h90a4e779__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_h90a4e779__0 = 0;
    CData/*0:0*/ soc__DOT__u_cpu__DOT____VdfgTmp_h019b9ea2__0;
    soc__DOT__u_cpu__DOT____VdfgTmp_h019b9ea2__0 = 0;
    SData/*11:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    CData/*2:0*/ __Vtableidx2;
    __Vtableidx2 = 0;
    CData/*2:0*/ __Vtableidx3;
    __Vtableidx3 = 0;
    // Body
    vlSelf->rx_full = (0x10U == (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count));
    vlSelf->tx_stb_out = (0U != (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count));
    vlSelf->soc__DOT__u_cpu__DOT__csr_addr = (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                              >> 0x14U);
    vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE = (1U 
                                                 & (vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                                                    >> 3U));
    vlSelf->soc__DOT__u_cpu__DOT__is_lui = (0x37U == 
                                            (0x7fU 
                                             & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->soc__DOT__u_cpu__DOT__is_auipc = (0x17U 
                                              == (0x7fU 
                                                  & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->soc__DOT__u_cpu__DOT__is_opimm = (0x13U 
                                              == (0x7fU 
                                                  & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->soc__DOT__u_cpu__DOT__is_op = (0x33U == 
                                           (0x7fU & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->soc__DOT__u_cpu__DOT__rd = (0x1fU & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                 >> 7U));
    vlSelf->soc__DOT__u_cpu__DOT__is_m_ext = (IData)(
                                                     (0x2000033U 
                                                      == 
                                                      (0xfe00007fU 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__instr)));
    vlSelf->soc__DOT__u_cpu__DOT__is_jal = (0x6fU == 
                                            (0x7fU 
                                             & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->soc__DOT__u_cpu__DOT__is_jalr = (0x67U 
                                             == (0x7fU 
                                                 & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->soc__DOT__u_cpu__DOT__mstatus_MPP = (3U 
                                                 & (vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                                                    >> 0xbU));
    vlSelf->soc__DOT__u_cpu__DOT__mstatus_MPIE = (1U 
                                                  & (vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                                                     >> 7U));
    vlSelf->soc__DOT__u_cpu__DOT__is_load = (3U == 
                                             (0x7fU 
                                              & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->soc__DOT__u_cpu__DOT__ld_size_c = (((0U 
                                                 == 
                                                 (7U 
                                                  & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                     >> 0xcU))) 
                                                | (4U 
                                                   == 
                                                   (7U 
                                                    & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                       >> 0xcU))))
                                                ? 0U
                                                : (
                                                   ((1U 
                                                     == 
                                                     (7U 
                                                      & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                         >> 0xcU))) 
                                                    | (5U 
                                                       == 
                                                       (7U 
                                                        & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                           >> 0xcU))))
                                                    ? 1U
                                                    : 2U));
    vlSelf->soc__DOT__u_cpu__DOT__is_store = (0x23U 
                                              == (0x7fU 
                                                  & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->soc__DOT__u_cpu__DOT__is_amo = (0x2fU == 
                                            (0x7fU 
                                             & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->soc__DOT__u_cpu__DOT__is_branch = (0x63U 
                                               == (0x7fU 
                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr));
    vlSelf->sim_finish = vlSelf->soc__DOT__sim_finish_reg;
    vlSelf->dbg_rdata = vlSelf->soc__DOT__ram[(0x7fffffU 
                                               & (vlSelf->dbg_addr 
                                                  >> 2U))];
    vlSelf->soc__DOT__u_uart__DOT__rx_push_ext = ((IData)(vlSelf->rx_stb_in) 
                                                  & (0x10U 
                                                     != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count)));
    vlSelf->tx_byte_out = vlSelf->soc__DOT__u_uart__DOT__txf
        [vlSelf->soc__DOT__u_uart__DOT__tx_tail];
    soc__DOT__u_cpu__DOT__ld_comb = (((QData)((IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_data2)) 
                                      << 0x20U) | (QData)((IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_data1)));
    vlSelf->soc__DOT__u_cpu__DOT__imm_j = (((- (IData)(
                                                       (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                        >> 0x1fU))) 
                                            << 0x15U) 
                                           | ((0x100000U 
                                               & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0xbU)) 
                                              | ((0xff000U 
                                                  & vlSelf->soc__DOT__u_cpu__DOT__instr) 
                                                 | ((0x800U 
                                                     & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                        >> 9U)) 
                                                    | (0x7feU 
                                                       & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                          >> 0x14U))))));
    vlSelf->soc__DOT__u_cpu__DOT__imm_b = (((- (IData)(
                                                       (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                        >> 0x1fU))) 
                                            << 0xdU) 
                                           | ((0x1000U 
                                               & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0x13U)) 
                                              | ((0x800U 
                                                  & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                     << 4U)) 
                                                 | ((0x7e0U 
                                                     & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                        >> 0x14U)) 
                                                    | (0x1eU 
                                                       & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                          >> 7U))))));
    vlSelf->soc__DOT__u_cpu__DOT__ld_unsigned_c = (
                                                   (4U 
                                                    == 
                                                    (7U 
                                                     & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                        >> 0xcU))) 
                                                   | (5U 
                                                      == 
                                                      (7U 
                                                       & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                          >> 0xcU))));
    soc__DOT__u_cpu__DOT____VdfgTmp_h019b9ea2__0 = 
        ((0U == (7U & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                       >> 0xcU))) | ((1U == (7U & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                   >> 0xcU))) 
                                     | (2U == (7U & 
                                               (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                >> 0xcU)))));
    soc__DOT__u_cpu__DOT__amo_calc = ((0x10U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                       ? ((8U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                           ? ((4U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                               ? ((2U 
                                                   & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                   ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                    : 
                                                   ((vlSelf->soc__DOT__u_cpu__DOT__amo_rs2 
                                                     > vlSelf->soc__DOT__u_cpu__DOT__amo_data)
                                                     ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                     : vlSelf->soc__DOT__u_cpu__DOT__amo_data)))
                                               : ((2U 
                                                   & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                   ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                    : 
                                                   ((vlSelf->soc__DOT__u_cpu__DOT__amo_rs2 
                                                     < vlSelf->soc__DOT__u_cpu__DOT__amo_data)
                                                     ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                     : vlSelf->soc__DOT__u_cpu__DOT__amo_data))))
                                           : ((4U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                               ? ((2U 
                                                   & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                   ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                    : 
                                                   (VL_GTS_III(32, vlSelf->soc__DOT__u_cpu__DOT__amo_rs2, vlSelf->soc__DOT__u_cpu__DOT__amo_data)
                                                     ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                     : vlSelf->soc__DOT__u_cpu__DOT__amo_data)))
                                               : ((2U 
                                                   & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                   ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                    : 
                                                   (VL_LTS_III(32, vlSelf->soc__DOT__u_cpu__DOT__amo_rs2, vlSelf->soc__DOT__u_cpu__DOT__amo_data)
                                                     ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                     : vlSelf->soc__DOT__u_cpu__DOT__amo_data)))))
                                       : ((8U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                           ? ((4U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                               ? ((2U 
                                                   & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                   ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                    : 
                                                   (vlSelf->soc__DOT__u_cpu__DOT__amo_rs2 
                                                    & vlSelf->soc__DOT__u_cpu__DOT__amo_data)))
                                               : ((2U 
                                                   & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                   ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                    : 
                                                   (vlSelf->soc__DOT__u_cpu__DOT__amo_rs2 
                                                    | vlSelf->soc__DOT__u_cpu__DOT__amo_data))))
                                           : ((4U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                               ? ((2U 
                                                   & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                   ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                    : 
                                                   (vlSelf->soc__DOT__u_cpu__DOT__amo_rs2 
                                                    ^ vlSelf->soc__DOT__u_cpu__DOT__amo_data)))
                                               : ((2U 
                                                   & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                   ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                   : 
                                                  ((1U 
                                                    & (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                                    : 
                                                   (vlSelf->soc__DOT__u_cpu__DOT__amo_rs2 
                                                    + vlSelf->soc__DOT__u_cpu__DOT__amo_data))))));
    vlSelf->soc__DOT__u_cpu__DOT__csr_is_write = ((1U 
                                                   == 
                                                   (7U 
                                                    & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                       >> 0xcU))) 
                                                  | ((IData)(
                                                             ((0x2000U 
                                                               == 
                                                               (0x7000U 
                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                              & (0U 
                                                                 != 
                                                                 (0x1fU 
                                                                  & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                     >> 0xfU))))) 
                                                     | ((IData)(
                                                                ((0x3000U 
                                                                  == 
                                                                  (0x7000U 
                                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                 & (0U 
                                                                    != 
                                                                    (0x1fU 
                                                                     & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                        >> 0xfU))))) 
                                                        | ((5U 
                                                            == 
                                                            (7U 
                                                             & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                >> 0xcU))) 
                                                           | (((6U 
                                                                == 
                                                                (7U 
                                                                 & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                    >> 0xcU))) 
                                                               | (7U 
                                                                  == 
                                                                  (7U 
                                                                   & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                      >> 0xcU)))) 
                                                              & (0U 
                                                                 != 
                                                                 (0x1fU 
                                                                  & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                     >> 0xfU))))))));
    vlSelf->soc__DOT__u_cpu__DOT__st_size_c = ((0U 
                                                == 
                                                (7U 
                                                 & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                    >> 0xcU)))
                                                ? 0U
                                                : (
                                                   (1U 
                                                    == 
                                                    (7U 
                                                     & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                        >> 0xcU)))
                                                    ? 1U
                                                    : 2U));
    __Vtableidx1 = (vlSelf->soc__DOT__u_cpu__DOT__instr 
                    >> 0x14U);
    soc__DOT__u_cpu__DOT__csr_valid = Vsoc__ConstPool__TABLE_hb7a70c8b_0
        [__Vtableidx1];
    soc__DOT__u_cpu__DOT__csr_is_counter = ((0xc00U 
                                             == (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                 >> 0x14U)) 
                                            | ((0xc01U 
                                                == 
                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                 >> 0x14U)) 
                                               | (0xc02U 
                                                  == 
                                                  (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                   >> 0x14U))));
    vlSelf->soc__DOT__mem_wstrb = ((6U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                    ? (IData)(vlSelf->soc__DOT__u_cpu__DOT__st_wstrb1)
                                    : ((7U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                        ? (IData)(vlSelf->soc__DOT__u_cpu__DOT__st_wstrb2)
                                        : 0xfU));
    soc__DOT__u_uart__DOT__iir_cause = (((0U != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count)) 
                                         & (IData)(vlSelf->soc__DOT__u_uart__DOT__ier))
                                         ? 2U : (((0U 
                                                   == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                  & ((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                     >> 1U))
                                                  ? 1U
                                                  : 0U));
    soc__DOT__u_cpu__DOT____VdfgTmp_he6a7b9b8__0 = 
        ((2U == (7U & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                       >> 0xcU))) | (3U == (7U & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0xcU))));
    soc__DOT__u_cpu__DOT____VdfgTmp_hed817e06__0 = 
        ((6U == (7U & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                       >> 0xcU))) | (7U == (7U & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0xcU))));
    soc__DOT__u_cpu__DOT____VdfgTmp_h90a4e779__0 = 
        ((0x73U == (0x7fU & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
         & (0U != (7U & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                         >> 0xcU))));
    vlSelf->soc__DOT__u_cpu__DOT__imm_i = (((- (IData)(
                                                       (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                        >> 0x1fU))) 
                                            << 0xcU) 
                                           | (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                              >> 0x14U));
    soc__DOT__u_cpu__DOT____VdfgTmp_h92bae4f2__0 = (IData)(
                                                           (0x73U 
                                                            == 
                                                            (0x707fU 
                                                             & vlSelf->soc__DOT__u_cpu__DOT__instr)));
    vlSelf->soc__DOT__u_plic__DOT__claim_id = 0U;
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xfffffffdU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [1U] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 1U)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 1U)) 
                                                    << 1U))));
    if ((2U & vlSelf->soc__DOT__u_plic__DOT__fire)) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 1U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xfffffffbU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [2U] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 2U)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 2U)) 
                                                    << 2U))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 2U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 2U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xfffffff7U 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [3U] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 3U)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 3U)) 
                                                    << 3U))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 3U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 3U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xffffffefU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [4U] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 4U)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 4U)) 
                                                    << 4U))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 4U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 4U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xffffffdfU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [5U] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 5U)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 5U)) 
                                                    << 5U))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 5U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 5U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xffffffbfU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [6U] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 6U)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 6U)) 
                                                    << 6U))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 6U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 6U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xffffff7fU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [7U] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 7U)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 7U)) 
                                                    << 7U))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 7U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 7U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xfffffeffU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [8U] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 8U)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 8U)) 
                                                    << 8U))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 8U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 8U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xfffffdffU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [9U] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 9U)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 9U)) 
                                                    << 9U))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 9U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 9U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xfffffbffU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffffc00U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (0xfffffc00U 
                                                       & (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                           << 9U) 
                                                          & ((0U 
                                                              == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                             << 0xaU)))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [0xaU] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 0xaU)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 0xaU)) 
                                                    << 0xaU))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0xaU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0xaU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xfffff7ffU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffff800U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [0xbU] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 0xbU)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 0xbU)) 
                                                    << 0xbU))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0xbU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0xbU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xffffefffU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xfffff000U 
                                              & (((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                      & (0U 
                                                         != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                     << 0xaU) 
                                                    | (((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                        << 9U) 
                                                       & ((0U 
                                                           == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                          << 0xaU))) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [0xcU] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 0xcU)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 0xcU)) 
                                                    << 0xcU))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0xcU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0xcU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = ((0xffffdfffU 
                                            & vlSelf->soc__DOT__u_plic__DOT__fire) 
                                           | (0xffffe000U 
                                              & ((((((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                     & (0U 
                                                        != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))) 
                                                    << 0xaU) 
                                                   & vlSelf->soc__DOT__u_plic__DOT__enable_reg) 
                                                  & ((vlSelf->soc__DOT__u_plic__DOT__priority_reg
                                                      [0xdU] 
                                                      > vlSelf->soc__DOT__u_plic__DOT__threshold_reg) 
                                                     << 0xdU)) 
                                                 & ((~ 
                                                     (vlSelf->soc__DOT__u_plic__DOT__in_service 
                                                      >> 0xdU)) 
                                                    << 0xdU))));
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0xdU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0xdU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xffffbfffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0xeU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0xeU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xffff7fffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0xfU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0xfU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xfffeffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x10U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x10U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xfffdffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x11U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x11U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xfffbffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x12U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x12U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xfff7ffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x13U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x13U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xffefffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x14U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x14U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xffdfffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x15U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x15U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xffbfffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x16U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x16U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xff7fffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x17U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x17U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xfeffffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x18U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x18U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xfdffffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x19U) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x19U;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xfbffffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x1aU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x1aU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xf7ffffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x1bU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x1bU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xefffffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x1cU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x1cU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xdfffffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x1dU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x1dU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xbfffffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x1eU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x1eU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0x7fffffffU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    if (((vlSelf->soc__DOT__u_plic__DOT__fire >> 0x1fU) 
         & (0U == (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
        vlSelf->soc__DOT__u_plic__DOT__claim_id = 0x1fU;
    }
    vlSelf->soc__DOT__u_plic__DOT__fire = (0xfffffffeU 
                                           & vlSelf->soc__DOT__u_plic__DOT__fire);
    soc__DOT__u_cpu__DOT____VdfgTmp_hb2337b87__0 = 
        vlSelf->soc__DOT__u_cpu__DOT__x[(0x1fU & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0x14U))];
    vlSelf->soc__DOT__mem_we = ((6U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                | ((7U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                   | (9U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))));
    soc__DOT__u_cpu__DOT____VdfgTmp_hbd8214b6__0 = 
        vlSelf->soc__DOT__u_cpu__DOT__x[(0x1fU & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0xfU))];
    vlSelf->soc__DOT__mem_addr = ((1U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                   ? vlSelf->soc__DOT__u_cpu__DOT__pc
                                   : ((3U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                       ? vlSelf->soc__DOT__u_cpu__DOT__ld_base
                                       : ((4U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                           ? ((IData)(4U) 
                                              + vlSelf->soc__DOT__u_cpu__DOT__ld_base)
                                           : ((6U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                               ? vlSelf->soc__DOT__u_cpu__DOT__st_base
                                               : ((7U 
                                                   == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                                   ? 
                                                  ((IData)(4U) 
                                                   + vlSelf->soc__DOT__u_cpu__DOT__st_base)
                                                   : vlSelf->soc__DOT__u_cpu__DOT__amo_addr)))));
    vlSelf->soc__DOT__u_cpu__DOT__ld_result = ((0U 
                                                == (IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_size))
                                                ? ((IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_unsigned)
                                                    ? 
                                                   (0xffU 
                                                    & (IData)(
                                                              (soc__DOT__u_cpu__DOT__ld_comb 
                                                               >> 
                                                               (0x18U 
                                                                & (vlSelf->soc__DOT__u_cpu__DOT__ld_A 
                                                                   << 3U)))))
                                                    : 
                                                   (((- (IData)(
                                                                (1U 
                                                                 & (IData)(
                                                                           (soc__DOT__u_cpu__DOT__ld_comb 
                                                                            >> 
                                                                            (0x3fU 
                                                                             & ((IData)(7U) 
                                                                                + 
                                                                                (0x18U 
                                                                                & (vlSelf->soc__DOT__u_cpu__DOT__ld_A 
                                                                                << 3U))))))))) 
                                                     << 8U) 
                                                    | (0xffU 
                                                       & (IData)(
                                                                 (soc__DOT__u_cpu__DOT__ld_comb 
                                                                  >> 
                                                                  (0x18U 
                                                                   & (vlSelf->soc__DOT__u_cpu__DOT__ld_A 
                                                                      << 3U)))))))
                                                : (
                                                   (1U 
                                                    == (IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_size))
                                                    ? 
                                                   ((IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_unsigned)
                                                     ? 
                                                    (0xffffU 
                                                     & (IData)(
                                                               (soc__DOT__u_cpu__DOT__ld_comb 
                                                                >> 
                                                                (0x18U 
                                                                 & (vlSelf->soc__DOT__u_cpu__DOT__ld_A 
                                                                    << 3U)))))
                                                     : 
                                                    (((- (IData)(
                                                                 (1U 
                                                                  & (IData)(
                                                                            (soc__DOT__u_cpu__DOT__ld_comb 
                                                                             >> 
                                                                             (0x3fU 
                                                                              & ((IData)(0xfU) 
                                                                                + 
                                                                                (0x18U 
                                                                                & (vlSelf->soc__DOT__u_cpu__DOT__ld_A 
                                                                                << 3U))))))))) 
                                                      << 0x10U) 
                                                     | (0xffffU 
                                                        & (IData)(
                                                                  (soc__DOT__u_cpu__DOT__ld_comb 
                                                                   >> 
                                                                   (0x18U 
                                                                    & (vlSelf->soc__DOT__u_cpu__DOT__ld_A 
                                                                       << 3U)))))))
                                                    : 
                                                   ((2U 
                                                     == (IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_size))
                                                     ? (IData)(
                                                               (soc__DOT__u_cpu__DOT__ld_comb 
                                                                >> 
                                                                (0x18U 
                                                                 & (vlSelf->soc__DOT__u_cpu__DOT__ld_A 
                                                                    << 3U))))
                                                     : 0U)));
    vlSelf->soc__DOT__u_cpu__DOT__csr_is_ro = ((0x301U 
                                                == 
                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                 >> 0x14U)) 
                                               | ((0x344U 
                                                   == 
                                                   (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                    >> 0x14U)) 
                                                  | ((0xf11U 
                                                      == 
                                                      (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                       >> 0x14U)) 
                                                     | ((0xf12U 
                                                         == 
                                                         (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                          >> 0x14U)) 
                                                        | ((0xf13U 
                                                            == 
                                                            (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                             >> 0x14U)) 
                                                           | ((0xf14U 
                                                               == 
                                                               (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                >> 0x14U)) 
                                                              | (IData)(soc__DOT__u_cpu__DOT__csr_is_counter)))))));
    soc__DOT__u_cpu__DOT__csr_illegal = (1U & ((~ (IData)(soc__DOT__u_cpu__DOT__csr_valid)) 
                                               | ((~ 
                                                   ((~ (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_is_write)) 
                                                    & (IData)(soc__DOT__u_cpu__DOT__csr_is_counter))) 
                                                  & (0U 
                                                     == (IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode)))));
    vlSelf->soc__DOT__u_cpu__DOT__is_csr_op = ((IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h90a4e779__0) 
                                               & ((1U 
                                                   == 
                                                   (7U 
                                                    & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                       >> 0xcU))) 
                                                  | ((2U 
                                                      == 
                                                      (7U 
                                                       & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                          >> 0xcU))) 
                                                     | ((3U 
                                                         == 
                                                         (7U 
                                                          & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                             >> 0xcU))) 
                                                        | ((5U 
                                                            == 
                                                            (7U 
                                                             & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                >> 0xcU))) 
                                                           | (IData)(soc__DOT__u_cpu__DOT____VdfgTmp_hed817e06__0))))));
    vlSelf->soc__DOT__u_cpu__DOT__exc_ebreak = ((IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h92bae4f2__0) 
                                                & (1U 
                                                   == 
                                                   (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                    >> 0x14U)));
    vlSelf->soc__DOT__u_cpu__DOT__is_mret = ((IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h92bae4f2__0) 
                                             & (0x302U 
                                                == 
                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                 >> 0x14U)));
    soc__DOT__u_cpu__DOT__is_ecall = ((IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h92bae4f2__0) 
                                      & (0U == (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                >> 0x14U)));
    soc__DOT__u_cpu__DOT__mip_val = (((IData)((0U != vlSelf->soc__DOT__u_plic__DOT__fire)) 
                                      << 0xbU) | ((
                                                   (vlSelf->soc__DOT__u_clint__DOT__mtime_cnt 
                                                    >= vlSelf->soc__DOT__u_clint__DOT__mtimecmp) 
                                                   << 7U) 
                                                  | (8U 
                                                     & (vlSelf->soc__DOT__u_clint__DOT__msip_reg 
                                                        << 3U))));
    if ((0U == (0x1fU & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                         >> 0x14U)))) {
        soc__DOT__u_cpu__DOT____VdfgTmp_h78d5e9a9__0 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__rs2_val = 0U;
    } else {
        soc__DOT__u_cpu__DOT____VdfgTmp_h78d5e9a9__0 
            = (0x1fU & soc__DOT__u_cpu__DOT____VdfgTmp_hb2337b87__0);
        vlSelf->soc__DOT__u_cpu__DOT__rs2_val = soc__DOT__u_cpu__DOT____VdfgTmp_hb2337b87__0;
    }
    vlSelf->soc__DOT__mem_req = ((1U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                 | ((3U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                    | ((4U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                       | (IData)(vlSelf->soc__DOT__mem_we))));
    vlSelf->soc__DOT__u_cpu__DOT__rs1_val = ((0U == 
                                              (0x1fU 
                                               & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0xfU)))
                                              ? 0U : soc__DOT__u_cpu__DOT____VdfgTmp_hbd8214b6__0);
    vlSelf->soc__DOT__u_plic__DOT__is_thresh = ((0x200000U 
                                                 <= 
                                                 (0x3fffffU 
                                                  & vlSelf->soc__DOT__mem_addr)) 
                                                & (0x200004U 
                                                   > 
                                                   (0x3fffffU 
                                                    & vlSelf->soc__DOT__mem_addr)));
    vlSelf->soc__DOT__u_plic__DOT__is_claim = ((0x200004U 
                                                <= 
                                                (0x3fffffU 
                                                 & vlSelf->soc__DOT__mem_addr)) 
                                               & (0x200008U 
                                                  > 
                                                  (0x3fffffU 
                                                   & vlSelf->soc__DOT__mem_addr)));
    vlSelf->soc__DOT__u_plic__DOT__is_enable = ((0x2000U 
                                                 <= 
                                                 (0x3fffffU 
                                                  & vlSelf->soc__DOT__mem_addr)) 
                                                & (0x2080U 
                                                   > 
                                                   (0x3fffffU 
                                                    & vlSelf->soc__DOT__mem_addr)));
    vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_u = ((IData)(soc__DOT__u_cpu__DOT__is_ecall) 
                                                 & (0U 
                                                    == (IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode)));
    vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_m = ((IData)(soc__DOT__u_cpu__DOT__is_ecall) 
                                                 & (3U 
                                                    == (IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode)));
    soc__DOT__u_cpu__DOT__irq_masked = (0x888U & (soc__DOT__u_cpu__DOT__mip_val 
                                                  & vlSelf->soc__DOT__u_cpu__DOT__mie));
    vlSelf->soc__DOT__u_cpu__DOT__csr_rdata = ((vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                >> 0x1fU)
                                                ? (
                                                   (0x40000000U 
                                                    & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                    ? 
                                                   ((0x20000000U 
                                                     & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                     ? 0U
                                                     : 
                                                    ((0x10000000U 
                                                      & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                      ? 0U
                                                      : 
                                                     ((0x8000000U 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                       ? 0U
                                                       : 
                                                      ((0x4000000U 
                                                        & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                        ? 0U
                                                        : 
                                                       ((0x2000000U 
                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                         ? 0U
                                                         : 
                                                        ((0x1000000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 0U
                                                          : 
                                                         ((0x800000U 
                                                           & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                           ? 0U
                                                           : 
                                                          ((0x400000U 
                                                            & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                            ? 0U
                                                            : 
                                                           ((0x200000U 
                                                             & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                             ? 
                                                            ((0x100000U 
                                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                              ? 0U
                                                              : (IData)(vlSelf->soc__DOT__u_cpu__DOT__instret_cnt))
                                                             : 
                                                            ((0x100000U 
                                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                              ? (IData)(vlSelf->soc__DOT__u_clint__DOT__mtime_cnt)
                                                              : (IData)(vlSelf->soc__DOT__u_cpu__DOT__cycle_cnt)))))))))))
                                                    : 0U)
                                                : (
                                                   (0x40000000U 
                                                    & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                    ? 0U
                                                    : 
                                                   ((0x20000000U 
                                                     & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                     ? 
                                                    ((0x10000000U 
                                                      & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                      ? 
                                                     ((0x8000000U 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                       ? 0U
                                                       : 
                                                      ((0x4000000U 
                                                        & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                        ? 
                                                       ((0x2000000U 
                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                         ? 0U
                                                         : 
                                                        ((0x1000000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 0U
                                                          : 
                                                         ((0x800000U 
                                                           & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                           ? 0U
                                                           : 
                                                          ((0x400000U 
                                                            & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                            ? 
                                                           ((0x200000U 
                                                             & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                             ? 0U
                                                             : 
                                                            ((0x100000U 
                                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                              ? 0U
                                                              : soc__DOT__u_cpu__DOT__mip_val))
                                                            : 
                                                           ((0x200000U 
                                                             & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                             ? 
                                                            ((0x100000U 
                                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                              ? vlSelf->soc__DOT__u_cpu__DOT__mtval
                                                              : vlSelf->soc__DOT__u_cpu__DOT__mcause)
                                                             : 
                                                            ((0x100000U 
                                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                              ? vlSelf->soc__DOT__u_cpu__DOT__mepc
                                                              : vlSelf->soc__DOT__u_cpu__DOT__mscratch))))))
                                                        : 
                                                       ((0x2000000U 
                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                         ? 0U
                                                         : 
                                                        ((0x1000000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 0U
                                                          : 
                                                         ((0x800000U 
                                                           & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                           ? 0U
                                                           : 
                                                          ((0x400000U 
                                                            & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                            ? 
                                                           ((0x200000U 
                                                             & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                             ? 
                                                            ((0x100000U 
                                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                              ? 0U
                                                              : vlSelf->soc__DOT__u_cpu__DOT__mcounteren)
                                                             : 
                                                            ((0x100000U 
                                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                              ? vlSelf->soc__DOT__u_cpu__DOT__mtvec
                                                              : vlSelf->soc__DOT__u_cpu__DOT__mie))
                                                            : 
                                                           ((0x200000U 
                                                             & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                             ? 
                                                            ((0x100000U 
                                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                              ? vlSelf->soc__DOT__u_cpu__DOT__mideleg
                                                              : vlSelf->soc__DOT__u_cpu__DOT__medeleg)
                                                             : 
                                                            ((0x100000U 
                                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                              ? 0x40001101U
                                                              : vlSelf->soc__DOT__u_cpu__DOT__mstatus))))))))
                                                      : 0U)
                                                     : 0U)));
    vlSelf->soc__DOT__mem_wdata = ((9U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                    ? ((3U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                        ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                        : soc__DOT__u_cpu__DOT__amo_calc)
                                    : ((6U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                        ? vlSelf->soc__DOT__u_cpu__DOT__st_wdata1
                                        : ((7U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                            ? vlSelf->soc__DOT__u_cpu__DOT__st_wdata2
                                            : vlSelf->soc__DOT__u_cpu__DOT__rs2_val)));
    vlSelf->soc__DOT__u_plic__DOT__bus_wr = ((IData)(vlSelf->soc__DOT__mem_req) 
                                             & ((IData)(vlSelf->soc__DOT__mem_we) 
                                                & (0x30U 
                                                   == 
                                                   (vlSelf->soc__DOT__mem_addr 
                                                    >> 0x16U))));
    vlSelf->soc__DOT__u_uart__DOT__rbr_pop = (((((IData)(vlSelf->soc__DOT__mem_req) 
                                                 & (~ (IData)(vlSelf->soc__DOT__mem_we))) 
                                                & (0x10000000U 
                                                   == 
                                                   (0xffff0004U 
                                                    & vlSelf->soc__DOT__mem_addr))) 
                                               & (~ 
                                                  ((IData)(vlSelf->soc__DOT__u_uart__DOT__lcr) 
                                                   >> 7U))) 
                                              & (((1U 
                                                   == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                                   ? 0xfU
                                                   : 
                                                  (0xfU 
                                                   & ((3U 
                                                       == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                                       ? 
                                                      ((0U 
                                                        == (IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_size))
                                                        ? 
                                                       ((IData)(1U) 
                                                        << 
                                                        (3U 
                                                         & vlSelf->soc__DOT__u_cpu__DOT__ld_A))
                                                        : 
                                                       ((1U 
                                                         == (IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_size))
                                                         ? 
                                                        ((IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_cross)
                                                          ? 
                                                         ((IData)(1U) 
                                                          << 
                                                          (3U 
                                                           & vlSelf->soc__DOT__u_cpu__DOT__ld_A))
                                                          : 
                                                         ((IData)(3U) 
                                                          << 
                                                          (3U 
                                                           & vlSelf->soc__DOT__u_cpu__DOT__ld_A)))
                                                         : 
                                                        ((IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_cross)
                                                          ? 
                                                         (~ 
                                                          (((IData)(1U) 
                                                            << 
                                                            (3U 
                                                             & vlSelf->soc__DOT__u_cpu__DOT__ld_A)) 
                                                           - (IData)(1U)))
                                                          : 0xfU)))
                                                       : 
                                                      ((4U 
                                                        == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                                        ? 
                                                       ((2U 
                                                         == (IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_size))
                                                         ? 
                                                        (((IData)(1U) 
                                                          << 
                                                          (3U 
                                                           & vlSelf->soc__DOT__u_cpu__DOT__ld_A)) 
                                                         - (IData)(1U))
                                                         : 1U)
                                                        : 0xfU)))) 
                                                 & (0U 
                                                    != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))));
    vlSelf->soc__DOT__u_plic__DOT__mem_rvalid = ((IData)(vlSelf->soc__DOT__mem_req) 
                                                 & ((~ (IData)(vlSelf->soc__DOT__mem_we)) 
                                                    & (0x30U 
                                                       == 
                                                       (vlSelf->soc__DOT__mem_addr 
                                                        >> 0x16U))));
    vlSelf->soc__DOT__u_uart__DOT__bus_wr = ((IData)(vlSelf->soc__DOT__mem_req) 
                                             & ((IData)(vlSelf->soc__DOT__mem_we) 
                                                & (0x1000U 
                                                   == 
                                                   (vlSelf->soc__DOT__mem_addr 
                                                    >> 0x10U))));
    soc__DOT__u_cpu__DOT____VdfgExtracted_hc83cd3d2__0 
        = ((0x80000000U == vlSelf->soc__DOT__u_cpu__DOT__rs1_val) 
           & (0xffffffffU == vlSelf->soc__DOT__u_cpu__DOT__rs2_val));
    soc__DOT__u_cpu__DOT__mul_uu = ((QData)((IData)(vlSelf->soc__DOT__u_cpu__DOT__rs1_val)) 
                                    * (QData)((IData)(vlSelf->soc__DOT__u_cpu__DOT__rs2_val)));
    soc__DOT__u_cpu__DOT____VdfgTmp_hae737b47__0 = 
        (((QData)((IData)((- (IData)(((0U != (0x1fU 
                                              & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                 >> 0xfU))) 
                                      & (soc__DOT__u_cpu__DOT____VdfgTmp_hbd8214b6__0 
                                         >> 0x1fU)))))) 
          << 0x20U) | (QData)((IData)(vlSelf->soc__DOT__u_cpu__DOT__rs1_val)));
    if ((0x4000U & vlSelf->soc__DOT__u_cpu__DOT__instr)) {
        soc__DOT__u_cpu__DOT__csr_wdata = (0x1fU & 
                                           (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                            >> 0xfU));
        vlSelf->soc__DOT__u_cpu__DOT__mld_res = ((0x2000U 
                                                  & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                  ? 
                                                 ((0x1000U 
                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                   ? 
                                                  ((0U 
                                                    == vlSelf->soc__DOT__u_cpu__DOT__rs2_val)
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__rs1_val
                                                    : 
                                                   VL_MODDIV_III(32, vlSelf->soc__DOT__u_cpu__DOT__rs1_val, vlSelf->soc__DOT__u_cpu__DOT__rs2_val))
                                                   : 
                                                  ((0U 
                                                    == vlSelf->soc__DOT__u_cpu__DOT__rs2_val)
                                                    ? vlSelf->soc__DOT__u_cpu__DOT__rs1_val
                                                    : 
                                                   ((IData)(soc__DOT__u_cpu__DOT____VdfgExtracted_hc83cd3d2__0)
                                                     ? 0U
                                                     : 
                                                    VL_MODDIVS_III(32, vlSelf->soc__DOT__u_cpu__DOT__rs1_val, vlSelf->soc__DOT__u_cpu__DOT__rs2_val))))
                                                  : 
                                                 ((0x1000U 
                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                   ? 
                                                  ((0U 
                                                    == vlSelf->soc__DOT__u_cpu__DOT__rs2_val)
                                                    ? 0xffffffffU
                                                    : 
                                                   VL_DIV_III(32, vlSelf->soc__DOT__u_cpu__DOT__rs1_val, vlSelf->soc__DOT__u_cpu__DOT__rs2_val))
                                                   : 
                                                  ((0U 
                                                    == vlSelf->soc__DOT__u_cpu__DOT__rs2_val)
                                                    ? 0xffffffffU
                                                    : 
                                                   ((IData)(soc__DOT__u_cpu__DOT____VdfgExtracted_hc83cd3d2__0)
                                                     ? 0x80000000U
                                                     : 
                                                    VL_DIVS_III(32, vlSelf->soc__DOT__u_cpu__DOT__rs1_val, vlSelf->soc__DOT__u_cpu__DOT__rs2_val)))));
    } else {
        soc__DOT__u_cpu__DOT__csr_wdata = vlSelf->soc__DOT__u_cpu__DOT__rs1_val;
        vlSelf->soc__DOT__u_cpu__DOT__mld_res = ((0x2000U 
                                                  & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                  ? 
                                                 ((0x1000U 
                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                   ? (IData)(
                                                             (soc__DOT__u_cpu__DOT__mul_uu 
                                                              >> 0x20U))
                                                   : (IData)(
                                                             ((soc__DOT__u_cpu__DOT____VdfgTmp_hae737b47__0 
                                                               * (QData)((IData)(vlSelf->soc__DOT__u_cpu__DOT__rs2_val))) 
                                                              >> 0x20U)))
                                                  : 
                                                 ((0x1000U 
                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                   ? (IData)(
                                                             ((soc__DOT__u_cpu__DOT____VdfgTmp_hae737b47__0 
                                                               * 
                                                               (((QData)((IData)(
                                                                                (- (IData)(
                                                                                ((0U 
                                                                                != 
                                                                                (0x1fU 
                                                                                & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x14U))) 
                                                                                & (soc__DOT__u_cpu__DOT____VdfgTmp_hb2337b87__0 
                                                                                >> 0x1fU)))))) 
                                                                 << 0x20U) 
                                                                | (QData)((IData)(vlSelf->soc__DOT__u_cpu__DOT__rs2_val)))) 
                                                              >> 0x20U))
                                                   : (IData)(soc__DOT__u_cpu__DOT__mul_uu)));
    }
    vlSelf->soc__DOT__u_cpu__DOT____VdfgExtracted_h65d21da4__0 
        = (vlSelf->soc__DOT__u_cpu__DOT__rs1_val + vlSelf->soc__DOT__u_cpu__DOT__imm_i);
    vlSelf->soc__DOT__u_cpu__DOT__st_A_c = (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                            + (((- (IData)(
                                                           (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                            >> 0x1fU))) 
                                                << 0xcU) 
                                               | ((0xfe0U 
                                                   & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                      >> 0x14U)) 
                                                  | (0x1fU 
                                                     & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                        >> 7U)))));
    soc__DOT__u_cpu__DOT____VdfgTmp_h83260073__0 = 
        VL_LTS_III(32, vlSelf->soc__DOT__u_cpu__DOT__rs1_val, vlSelf->soc__DOT__u_cpu__DOT__rs2_val);
    soc__DOT__u_cpu__DOT____VdfgTmp_h83122024__0 = 
        (vlSelf->soc__DOT__u_cpu__DOT__rs1_val < vlSelf->soc__DOT__u_cpu__DOT__rs2_val);
    soc__DOT__u_plic__DOT__rdata = 0U;
    if ((0x80U > (0x3fffffU & vlSelf->soc__DOT__mem_addr))) {
        soc__DOT__u_plic__DOT__rdata = vlSelf->soc__DOT__u_plic__DOT__priority_reg
            [(0x1fU & (vlSelf->soc__DOT__mem_addr >> 2U))];
    } else if (((IData)(vlSelf->soc__DOT__u_plic__DOT__is_enable) 
                & (0U == (0xfcU & vlSelf->soc__DOT__mem_addr)))) {
        soc__DOT__u_plic__DOT__rdata = vlSelf->soc__DOT__u_plic__DOT__enable_reg;
    } else if (vlSelf->soc__DOT__u_plic__DOT__is_thresh) {
        soc__DOT__u_plic__DOT__rdata = vlSelf->soc__DOT__u_plic__DOT__threshold_reg;
    } else if (vlSelf->soc__DOT__u_plic__DOT__is_claim) {
        soc__DOT__u_plic__DOT__rdata = vlSelf->soc__DOT__u_plic__DOT__claim_id;
    }
    vlSelf->soc__DOT__u_cpu__DOT__exc_any = (1U & (
                                                   (~ 
                                                    ((0x37U 
                                                      == 
                                                      (0x7fU 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                     | ((0x17U 
                                                         == 
                                                         (0x7fU 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                        | ((0x6fU 
                                                            == 
                                                            (0x7fU 
                                                             & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                           | ((0x67U 
                                                               == 
                                                               (0x7fU 
                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                              | ((0x63U 
                                                                  == 
                                                                  (0x7fU 
                                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                 | ((3U 
                                                                     == 
                                                                     (0x7fU 
                                                                      & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                    | ((0x23U 
                                                                        == 
                                                                        (0x7fU 
                                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                       | ((0x13U 
                                                                           == 
                                                                           (0x7fU 
                                                                            & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                          | ((0x33U 
                                                                              == 
                                                                              (0x7fU 
                                                                               & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                             | ((0x73U 
                                                                                == 
                                                                                (0x7fU 
                                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                                | ((0xfU 
                                                                                == 
                                                                                (0x7fU 
                                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                                | (0x2fU 
                                                                                == 
                                                                                (0x7fU 
                                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)))))))))))))) 
                                                   | (((0x63U 
                                                        == 
                                                        (0x7fU 
                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                       & (IData)(soc__DOT__u_cpu__DOT____VdfgTmp_he6a7b9b8__0)) 
                                                      | (((0x67U 
                                                           == 
                                                           (0x7fU 
                                                            & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                          & (0U 
                                                             != 
                                                             (7U 
                                                              & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                 >> 0xcU)))) 
                                                         | (((~ 
                                                              ((IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h019b9ea2__0) 
                                                               | (IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_unsigned_c))) 
                                                             & (3U 
                                                                == 
                                                                (0x7fU 
                                                                 & vlSelf->soc__DOT__u_cpu__DOT__instr))) 
                                                            | (((~ (IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h019b9ea2__0)) 
                                                                & (0x23U 
                                                                   == 
                                                                   (0x7fU 
                                                                    & vlSelf->soc__DOT__u_cpu__DOT__instr))) 
                                                               | (((0x33U 
                                                                    == 
                                                                    (0x7fU 
                                                                     & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                   & ((0U 
                                                                       != 
                                                                       (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                        >> 0x19U)) 
                                                                      & ((0x20U 
                                                                          != 
                                                                          (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                           >> 0x19U)) 
                                                                         & (1U 
                                                                            != 
                                                                            (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                             >> 0x19U))))) 
                                                                  | (((0x13U 
                                                                       == 
                                                                       (0x7fU 
                                                                        & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                      & ((IData)(
                                                                                ((0x1000U 
                                                                                == 
                                                                                (0x7000U 
                                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                                & (0U 
                                                                                != 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x19U)))) 
                                                                         | (IData)(
                                                                                ((0x5000U 
                                                                                == 
                                                                                (0x7000U 
                                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                                & ((0U 
                                                                                != 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x19U)) 
                                                                                & (0x20U 
                                                                                != 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x19U))))))) 
                                                                     | (((~ (IData)(
                                                                                ((0x2000U 
                                                                                == 
                                                                                (0x7000U 
                                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                                & ((0U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | ((1U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | ((2U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | ((3U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | ((4U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | ((8U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | ((0xcU 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | ((0x10U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | ((0x14U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | ((0x18U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU)) 
                                                                                | (0x1cU 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x1bU))))))))))))))) 
                                                                         & (0x2fU 
                                                                            == 
                                                                            (0x7fU 
                                                                             & vlSelf->soc__DOT__u_cpu__DOT__instr))) 
                                                                        | (((~ 
                                                                             ((IData)(
                                                                                ((0U 
                                                                                == 
                                                                                (0x7000U 
                                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                                & ((0U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x14U)) 
                                                                                | ((1U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x14U)) 
                                                                                | ((0x302U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x14U)) 
                                                                                | (0x105U 
                                                                                == 
                                                                                (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                                >> 0x14U))))))) 
                                                                              | ((~ (IData)(soc__DOT__u_cpu__DOT__csr_illegal)) 
                                                                                & (IData)(vlSelf->soc__DOT__u_cpu__DOT__is_csr_op)))) 
                                                                            & (0x73U 
                                                                               == 
                                                                               (0x7fU 
                                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr))) 
                                                                           | (((IData)(vlSelf->soc__DOT__u_cpu__DOT__is_mret) 
                                                                               & (3U 
                                                                                != (IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode))) 
                                                                              | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_u) 
                                                                                | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_m) 
                                                                                | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__exc_ebreak) 
                                                                                | ((IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h90a4e779__0) 
                                                                                & (IData)(soc__DOT__u_cpu__DOT__csr_illegal))))))))))))))));
    vlSelf->soc__DOT__u_cpu__DOT__irq_cause = ((0x800U 
                                                & soc__DOT__u_cpu__DOT__irq_masked)
                                                ? 0xbU
                                                : (
                                                   (0x80U 
                                                    & soc__DOT__u_cpu__DOT__irq_masked)
                                                    ? 7U
                                                    : 3U));
    vlSelf->soc__DOT__u_cpu__DOT__irq_taken = ((0U 
                                                != soc__DOT__u_cpu__DOT__irq_masked) 
                                               & ((0U 
                                                   == (IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode)) 
                                                  | (vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                                                     >> 3U)));
    soc__DOT__u_uart__DOT____VdfgTmp_hed8d8bb2__0 = 
        ((~ (vlSelf->soc__DOT__mem_addr >> 2U)) & (IData)(vlSelf->soc__DOT__u_uart__DOT__bus_wr));
    soc__DOT__u_cpu__DOT__csr_setmask = (((IData)(soc__DOT__u_cpu__DOT____VdfgTmp_he6a7b9b8__0) 
                                          | (IData)(soc__DOT__u_cpu__DOT____VdfgTmp_hed817e06__0))
                                          ? soc__DOT__u_cpu__DOT__csr_wdata
                                          : 0U);
    if ((0U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__st_size_c))) {
        vlSelf->soc__DOT__u_cpu__DOT__st_n1_c = 1U;
        vlSelf->soc__DOT__u_cpu__DOT__st_n2_c = 0U;
    } else if ((1U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__st_size_c))) {
        vlSelf->soc__DOT__u_cpu__DOT__st_n1_c = (7U 
                                                 & ((2U 
                                                     <= 
                                                     (7U 
                                                      & ((IData)(4U) 
                                                         - 
                                                         (3U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__st_A_c))))
                                                     ? 2U
                                                     : 1U));
        vlSelf->soc__DOT__u_cpu__DOT__st_n2_c = ((1U 
                                                  == 
                                                  (7U 
                                                   & ((IData)(4U) 
                                                      - 
                                                      (3U 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__st_A_c))))
                                                  ? 1U
                                                  : 0U);
    } else {
        vlSelf->soc__DOT__u_cpu__DOT__st_n1_c = (7U 
                                                 & ((IData)(4U) 
                                                    - 
                                                    (3U 
                                                     & vlSelf->soc__DOT__u_cpu__DOT__st_A_c)));
        vlSelf->soc__DOT__u_cpu__DOT__st_n2_c = (3U 
                                                 & vlSelf->soc__DOT__u_cpu__DOT__st_A_c);
    }
    vlSelf->soc__DOT__u_cpu__DOT__alu_res = ((0x40U 
                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                              ? 0U : 
                                             ((0x20U 
                                               & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                               ? ((0x10U 
                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                   ? 
                                                  ((8U 
                                                    & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                    ? 0U
                                                    : 
                                                   ((4U 
                                                     & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                     ? 
                                                    ((2U 
                                                      & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                      ? 
                                                     ((1U 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                       ? 
                                                      (0xfffff000U 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                       : 0U)
                                                      : 0U)
                                                     : 
                                                    ((2U 
                                                      & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                      ? 
                                                     ((1U 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                       ? 
                                                      ((0x4000U 
                                                        & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                        ? 
                                                       ((0x2000U 
                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                         ? 
                                                        ((0x1000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 
                                                         (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__rs2_val)
                                                          : 
                                                         (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                          | vlSelf->soc__DOT__u_cpu__DOT__rs2_val))
                                                         : 
                                                        ((0x1000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 
                                                         ((0x40000000U 
                                                           & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                           ? 
                                                          VL_SHIFTRS_III(32,32,5, vlSelf->soc__DOT__u_cpu__DOT__rs1_val, (IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h78d5e9a9__0))
                                                           : 
                                                          (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                           >> (IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h78d5e9a9__0)))
                                                          : 
                                                         (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                          ^ vlSelf->soc__DOT__u_cpu__DOT__rs2_val)))
                                                        : 
                                                       ((0x2000U 
                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                         ? 
                                                        ((0x1000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 
                                                         ((IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h83122024__0)
                                                           ? 1U
                                                           : 0U)
                                                          : 
                                                         ((IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h83260073__0)
                                                           ? 1U
                                                           : 0U))
                                                         : 
                                                        ((0x1000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 
                                                         (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                          << (IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h78d5e9a9__0))
                                                          : 
                                                         ((0x40000000U 
                                                           & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                           ? 
                                                          (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                           - vlSelf->soc__DOT__u_cpu__DOT__rs2_val)
                                                           : 
                                                          (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                           + vlSelf->soc__DOT__u_cpu__DOT__rs2_val)))))
                                                       : 0U)
                                                      : 0U)))
                                                   : 0U)
                                               : ((0x10U 
                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                   ? 
                                                  ((8U 
                                                    & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                    ? 0U
                                                    : 
                                                   ((4U 
                                                     & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                     ? 
                                                    ((2U 
                                                      & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                      ? 
                                                     ((1U 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                       ? 
                                                      (vlSelf->soc__DOT__u_cpu__DOT__pc 
                                                       + 
                                                       (0xfffff000U 
                                                        & vlSelf->soc__DOT__u_cpu__DOT__instr))
                                                       : 0U)
                                                      : 0U)
                                                     : 
                                                    ((2U 
                                                      & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                      ? 
                                                     ((1U 
                                                       & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                       ? 
                                                      ((0x4000U 
                                                        & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                        ? 
                                                       ((0x2000U 
                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                         ? 
                                                        ((0x1000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 
                                                         (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__imm_i)
                                                          : 
                                                         (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                          | vlSelf->soc__DOT__u_cpu__DOT__imm_i))
                                                         : 
                                                        ((0x1000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 
                                                         ((0x40000000U 
                                                           & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                           ? 
                                                          VL_SHIFTRS_III(32,32,5, vlSelf->soc__DOT__u_cpu__DOT__rs1_val, 
                                                                         (0x1fU 
                                                                          & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                                             >> 0x14U)))
                                                           : 
                                                          (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                           >> 
                                                           (0x1fU 
                                                            & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                               >> 0x14U))))
                                                          : 
                                                         (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                          ^ vlSelf->soc__DOT__u_cpu__DOT__imm_i)))
                                                        : 
                                                       ((0x2000U 
                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                         ? 
                                                        ((0x1000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 
                                                         ((vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                           < vlSelf->soc__DOT__u_cpu__DOT__imm_i)
                                                           ? 1U
                                                           : 0U)
                                                          : 
                                                         (VL_LTS_III(32, vlSelf->soc__DOT__u_cpu__DOT__rs1_val, vlSelf->soc__DOT__u_cpu__DOT__imm_i)
                                                           ? 1U
                                                           : 0U))
                                                         : 
                                                        ((0x1000U 
                                                          & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                          ? 
                                                         (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                          << 
                                                          (0x1fU 
                                                           & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                              >> 0x14U)))
                                                          : vlSelf->soc__DOT__u_cpu__DOT____VdfgExtracted_h65d21da4__0)))
                                                       : 0U)
                                                      : 0U)))
                                                   : 0U)));
    vlSelf->soc__DOT__u_cpu__DOT__branch_taken = ((IData)(
                                                          ((0U 
                                                            == 
                                                            (0x7000U 
                                                             & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                           & (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                              == vlSelf->soc__DOT__u_cpu__DOT__rs2_val))) 
                                                  | ((IData)(
                                                             ((0x1000U 
                                                               == 
                                                               (0x7000U 
                                                                & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                              & (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                                 != vlSelf->soc__DOT__u_cpu__DOT__rs2_val))) 
                                                     | ((IData)(
                                                                ((0x4000U 
                                                                  == 
                                                                  (0x7000U 
                                                                   & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                 & (IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h83260073__0))) 
                                                        | ((IData)(
                                                                   ((0x5000U 
                                                                     == 
                                                                     (0x7000U 
                                                                      & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                    & VL_GTES_III(32, vlSelf->soc__DOT__u_cpu__DOT__rs1_val, vlSelf->soc__DOT__u_cpu__DOT__rs2_val))) 
                                                           | ((IData)(
                                                                      ((0x6000U 
                                                                        == 
                                                                        (0x7000U 
                                                                         & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                       & (IData)(soc__DOT__u_cpu__DOT____VdfgTmp_h83122024__0))) 
                                                              | (IData)(
                                                                        ((0x7000U 
                                                                          == 
                                                                          (0x7000U 
                                                                           & vlSelf->soc__DOT__u_cpu__DOT__instr)) 
                                                                         & (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                                                            >= vlSelf->soc__DOT__u_cpu__DOT__rs2_val))))))));
    vlSelf->soc__DOT__mem_rdata = ((0x40U == (vlSelf->soc__DOT__mem_addr 
                                              >> 0x19U))
                                    ? vlSelf->soc__DOT__ram
                                   [(0x7fffffU & (vlSelf->soc__DOT__mem_addr 
                                                  >> 2U))]
                                    : ((0x200U == (vlSelf->soc__DOT__mem_addr 
                                                   >> 0x10U))
                                        ? (((IData)(vlSelf->soc__DOT__mem_req) 
                                            & ((~ (IData)(vlSelf->soc__DOT__mem_we)) 
                                               & (0x200U 
                                                  == 
                                                  (vlSelf->soc__DOT__mem_addr 
                                                   >> 0x10U))))
                                            ? ((0U 
                                                == 
                                                (0xffffU 
                                                 & vlSelf->soc__DOT__mem_addr))
                                                ? vlSelf->soc__DOT__u_clint__DOT__msip_reg
                                                : (
                                                   (0xbff8U 
                                                    == 
                                                    (0xffffU 
                                                     & vlSelf->soc__DOT__mem_addr))
                                                    ? (IData)(vlSelf->soc__DOT__u_clint__DOT__mtime_cnt)
                                                    : 
                                                   ((0xbffcU 
                                                     == 
                                                     (0xffffU 
                                                      & vlSelf->soc__DOT__mem_addr))
                                                     ? (IData)(
                                                               (vlSelf->soc__DOT__u_clint__DOT__mtime_cnt 
                                                                >> 0x20U))
                                                     : 
                                                    ((0x4000U 
                                                      == 
                                                      (0xffffU 
                                                       & vlSelf->soc__DOT__mem_addr))
                                                      ? (IData)(vlSelf->soc__DOT__u_clint__DOT__mtimecmp)
                                                      : 
                                                     ((0x4004U 
                                                       == 
                                                       (0xffffU 
                                                        & vlSelf->soc__DOT__mem_addr))
                                                       ? (IData)(
                                                                 (vlSelf->soc__DOT__u_clint__DOT__mtimecmp 
                                                                  >> 0x20U))
                                                       : 0U)))))
                                            : 0U) : 
                                       ((0x30U == (vlSelf->soc__DOT__mem_addr 
                                                   >> 0x16U))
                                         ? ((IData)(vlSelf->soc__DOT__u_plic__DOT__mem_rvalid)
                                             ? soc__DOT__u_plic__DOT__rdata
                                             : 0U) : 
                                        ((0x1000U == 
                                          (vlSelf->soc__DOT__mem_addr 
                                           >> 0x10U))
                                          ? ((4U & vlSelf->soc__DOT__mem_addr)
                                              ? (((IData)(vlSelf->soc__DOT__u_uart__DOT__scr) 
                                                  << 0x18U) 
                                                 | (((0U 
                                                      == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                     << 0xeU) 
                                                    | (((0U 
                                                         == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                        << 0xdU) 
                                                       | (((0U 
                                                            != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count)) 
                                                           << 8U) 
                                                          | (IData)(vlSelf->soc__DOT__u_uart__DOT__mcr)))))
                                              : (((IData)(vlSelf->soc__DOT__u_uart__DOT__lcr) 
                                                  << 0x18U) 
                                                 | ((((IData)(vlSelf->soc__DOT__u_uart__DOT__fifo_en)
                                                       ? 3U
                                                       : 0U) 
                                                     << 0x16U) 
                                                    | (((IData)(soc__DOT__u_uart__DOT__iir_cause) 
                                                        << 0x11U) 
                                                       | (((0U 
                                                            == (IData)(soc__DOT__u_uart__DOT__iir_cause)) 
                                                           << 0x10U) 
                                                          | ((((0x80U 
                                                                & (IData)(vlSelf->soc__DOT__u_uart__DOT__lcr))
                                                                ? (IData)(vlSelf->soc__DOT__u_uart__DOT__dll_hi)
                                                                : (IData)(vlSelf->soc__DOT__u_uart__DOT__ier)) 
                                                              << 8U) 
                                                             | ((0x80U 
                                                                 & (IData)(vlSelf->soc__DOT__u_uart__DOT__lcr))
                                                                 ? (IData)(vlSelf->soc__DOT__u_uart__DOT__dll_lo)
                                                                 : 
                                                                vlSelf->soc__DOT__u_uart__DOT__rxf
                                                                [vlSelf->soc__DOT__u_uart__DOT__rx_tail])))))))
                                          : 0U))));
    vlSelf->soc__DOT__u_uart__DOT__thr_push = ((IData)(soc__DOT__u_uart__DOT____VdfgTmp_hed8d8bb2__0) 
                                               & ((IData)(vlSelf->soc__DOT__mem_wstrb) 
                                                  & ((~ 
                                                      ((IData)(vlSelf->soc__DOT__u_uart__DOT__lcr) 
                                                       >> 7U)) 
                                                     & (0x10U 
                                                        != (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)))));
    vlSelf->soc__DOT__u_uart__DOT__wr_r2 = ((IData)(soc__DOT__u_uart__DOT____VdfgTmp_hed8d8bb2__0) 
                                            & ((IData)(vlSelf->soc__DOT__mem_wstrb) 
                                               >> 2U));
    vlSelf->soc__DOT__u_cpu__DOT__csr_new = ((0x2000U 
                                              & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                              ? ((0x1000U 
                                                  & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                  ? 
                                                 (vlSelf->soc__DOT__u_cpu__DOT__csr_rdata 
                                                  & (~ soc__DOT__u_cpu__DOT__csr_setmask))
                                                  : 
                                                 (vlSelf->soc__DOT__u_cpu__DOT__csr_rdata 
                                                  | soc__DOT__u_cpu__DOT__csr_setmask))
                                              : ((0x1000U 
                                                  & vlSelf->soc__DOT__u_cpu__DOT__instr)
                                                  ? soc__DOT__u_cpu__DOT__csr_wdata
                                                  : vlSelf->soc__DOT__u_cpu__DOT__csr_rdata));
    __Vtableidx2 = vlSelf->soc__DOT__u_cpu__DOT__st_n1_c;
    vlSelf->soc__DOT__u_cpu__DOT__mask1_lut = Vsoc__ConstPool__TABLE_hed1b09a9_0
        [__Vtableidx2];
    __Vtableidx3 = vlSelf->soc__DOT__u_cpu__DOT__st_n2_c;
    vlSelf->soc__DOT__u_cpu__DOT__mask2_lut = Vsoc__ConstPool__TABLE_hed1b09a9_0
        [__Vtableidx3];
    vlSelf->soc__DOT__u_cpu__DOT__ctrl_next_pc = ((0x6fU 
                                                   == 
                                                   (0x7fU 
                                                    & vlSelf->soc__DOT__u_cpu__DOT__instr))
                                                   ? 
                                                  (vlSelf->soc__DOT__u_cpu__DOT__pc 
                                                   + vlSelf->soc__DOT__u_cpu__DOT__imm_j)
                                                   : 
                                                  ((0x67U 
                                                    == 
                                                    (0x7fU 
                                                     & vlSelf->soc__DOT__u_cpu__DOT__instr))
                                                    ? 
                                                   (0xfffffffeU 
                                                    & vlSelf->soc__DOT__u_cpu__DOT____VdfgExtracted_h65d21da4__0)
                                                    : 
                                                   ((0x63U 
                                                     == 
                                                     (0x7fU 
                                                      & vlSelf->soc__DOT__u_cpu__DOT__instr))
                                                     ? 
                                                    ((IData)(vlSelf->soc__DOT__u_cpu__DOT__branch_taken)
                                                      ? 
                                                     (vlSelf->soc__DOT__u_cpu__DOT__pc 
                                                      + vlSelf->soc__DOT__u_cpu__DOT__imm_b)
                                                      : 
                                                     ((IData)(4U) 
                                                      + vlSelf->soc__DOT__u_cpu__DOT__pc))
                                                     : 
                                                    ((IData)(4U) 
                                                     + vlSelf->soc__DOT__u_cpu__DOT__pc))));
    vlSelf->soc__DOT__u_uart__DOT__rx_push_lp = ((IData)(vlSelf->soc__DOT__u_uart__DOT__thr_push) 
                                                 & (((IData)(vlSelf->soc__DOT__u_uart__DOT__mcr) 
                                                     >> 4U) 
                                                    & (0x10U 
                                                       != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count))));
    vlSelf->soc__DOT__u_uart__DOT__fcr_clr_rx = ((IData)(vlSelf->soc__DOT__u_uart__DOT__wr_r2) 
                                                 & (vlSelf->soc__DOT__mem_wdata 
                                                    >> 0x11U));
    vlSelf->soc__DOT__u_uart__DOT__fcr_clr_tx = ((IData)(vlSelf->soc__DOT__u_uart__DOT__wr_r2) 
                                                 & (vlSelf->soc__DOT__mem_wdata 
                                                    >> 0x12U));
}

VL_ATTR_COLD void Vsoc___024root___eval_stl(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_stl\n"); );
    // Body
    if ((1ULL & vlSelf->__VstlTriggered.word(0U))) {
        Vsoc___024root___stl_sequent__TOP__0(vlSelf);
    }
}

VL_ATTR_COLD void Vsoc___024root___eval_triggers__stl(Vsoc___024root* vlSelf);

VL_ATTR_COLD bool Vsoc___024root___eval_phase__stl(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_phase__stl\n"); );
    // Init
    CData/*0:0*/ __VstlExecute;
    // Body
    Vsoc___024root___eval_triggers__stl(vlSelf);
    __VstlExecute = vlSelf->__VstlTriggered.any();
    if (__VstlExecute) {
        Vsoc___024root___eval_stl(vlSelf);
    }
    return (__VstlExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsoc___024root___dump_triggers__ico(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___dump_triggers__ico\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VicoTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        VL_DBG_MSGF("         'ico' region trigger index 0 is active: Internal 'ico' trigger - first iteration\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsoc___024root___dump_triggers__act(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VactTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VactTriggered.word(0U))) {
        VL_DBG_MSGF("         'act' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsoc___024root___dump_triggers__nba(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___dump_triggers__nba\n"); );
    // Body
    if ((1U & (~ (IData)(vlSelf->__VnbaTriggered.any())))) {
        VL_DBG_MSGF("         No triggers active\n");
    }
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        VL_DBG_MSGF("         'nba' region trigger index 0 is active: @(posedge clk)\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vsoc___024root___ctor_var_reset(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___ctor_var_reset\n"); );
    // Body
    vlSelf->clk = VL_RAND_RESET_I(1);
    vlSelf->rst_n = VL_RAND_RESET_I(1);
    vlSelf->boot_a0 = VL_RAND_RESET_I(32);
    vlSelf->boot_a1 = VL_RAND_RESET_I(32);
    vlSelf->dbg_we = VL_RAND_RESET_I(1);
    vlSelf->dbg_addr = VL_RAND_RESET_I(32);
    vlSelf->dbg_wdata = VL_RAND_RESET_I(32);
    vlSelf->dbg_rdata = VL_RAND_RESET_I(32);
    vlSelf->sim_finish = VL_RAND_RESET_I(1);
    vlSelf->rx_stb_in = VL_RAND_RESET_I(1);
    vlSelf->rx_byte_in = VL_RAND_RESET_I(8);
    vlSelf->rx_full = VL_RAND_RESET_I(1);
    vlSelf->tx_stb_out = VL_RAND_RESET_I(1);
    vlSelf->tx_byte_out = VL_RAND_RESET_I(8);
    vlSelf->soc__DOT__mem_req = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__mem_we = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__mem_addr = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__mem_wdata = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__mem_wstrb = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__mem_rdata = VL_RAND_RESET_I(32);
    for (int __Vi0 = 0; __Vi0 < 8388608; ++__Vi0) {
        vlSelf->soc__DOT__ram[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->soc__DOT__sim_finish_reg = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_clint__DOT__msip_reg = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_clint__DOT__mtimecmp = VL_RAND_RESET_Q(64);
    vlSelf->soc__DOT__u_clint__DOT__mtime_cnt = VL_RAND_RESET_Q(64);
    vlSelf->soc__DOT__u_clint__DOT__tick_div = VL_RAND_RESET_I(16);
    vlSelf->soc__DOT__u_plic__DOT__mem_rvalid = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->soc__DOT__u_plic__DOT__enable_reg = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_plic__DOT__threshold_reg = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_plic__DOT__in_service = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_plic__DOT__fire = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_plic__DOT__claim_id = VL_RAND_RESET_I(5);
    vlSelf->soc__DOT__u_plic__DOT__bus_wr = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_plic__DOT__is_enable = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_plic__DOT__is_thresh = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_plic__DOT__is_claim = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_uart__DOT__ier = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_uart__DOT__lcr = VL_RAND_RESET_I(8);
    vlSelf->soc__DOT__u_uart__DOT__mcr = VL_RAND_RESET_I(8);
    vlSelf->soc__DOT__u_uart__DOT__scr = VL_RAND_RESET_I(8);
    vlSelf->soc__DOT__u_uart__DOT__dll_lo = VL_RAND_RESET_I(8);
    vlSelf->soc__DOT__u_uart__DOT__dll_hi = VL_RAND_RESET_I(8);
    vlSelf->soc__DOT__u_uart__DOT__fifo_en = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_uart__DOT__bus_wr = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_uart__DOT__wr_r2 = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_uart__DOT__fcr_clr_rx = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_uart__DOT__fcr_clr_tx = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->soc__DOT__u_uart__DOT__txf[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->soc__DOT__u_uart__DOT__tx_head = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_uart__DOT__tx_tail = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_uart__DOT__tx_count = VL_RAND_RESET_I(5);
    vlSelf->soc__DOT__u_uart__DOT__thr_push = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 16; ++__Vi0) {
        vlSelf->soc__DOT__u_uart__DOT__rxf[__Vi0] = VL_RAND_RESET_I(8);
    }
    vlSelf->soc__DOT__u_uart__DOT__rx_head = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_uart__DOT__rx_tail = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_uart__DOT__rx_count = VL_RAND_RESET_I(5);
    vlSelf->soc__DOT__u_uart__DOT__rx_push_ext = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_uart__DOT__rx_push_lp = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_uart__DOT__rbr_pop = VL_RAND_RESET_I(1);
    for (int __Vi0 = 0; __Vi0 < 32; ++__Vi0) {
        vlSelf->soc__DOT__u_cpu__DOT__x[__Vi0] = VL_RAND_RESET_I(32);
    }
    vlSelf->soc__DOT__u_cpu__DOT__pc = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__instr = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__rd = VL_RAND_RESET_I(5);
    vlSelf->soc__DOT__u_cpu__DOT__rs1_val = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__rs2_val = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__imm_i = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__imm_b = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__imm_j = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__alu_res = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__is_m_ext = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__mld_res = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__mstatus = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__mie = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__mtvec = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__mscratch = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__mepc = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__mcause = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__mtval = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__medeleg = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__mideleg = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__mcounteren = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__priv_mode = VL_RAND_RESET_I(2);
    vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__mstatus_MPIE = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__mstatus_MPP = VL_RAND_RESET_I(2);
    vlSelf->soc__DOT__u_cpu__DOT__cycle_cnt = VL_RAND_RESET_Q(64);
    vlSelf->soc__DOT__u_cpu__DOT__instret_cnt = VL_RAND_RESET_Q(64);
    vlSelf->soc__DOT__u_cpu__DOT__csr_addr = VL_RAND_RESET_I(12);
    vlSelf->soc__DOT__u_cpu__DOT__csr_rdata = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__csr_is_write = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__csr_new = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__csr_is_ro = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__irq_taken = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__irq_cause = VL_RAND_RESET_I(5);
    vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_u = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_m = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__exc_ebreak = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__ld_A = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__ld_base = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__ld_size = VL_RAND_RESET_I(2);
    vlSelf->soc__DOT__u_cpu__DOT__ld_unsigned = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__ld_data1 = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__ld_data2 = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__st_base = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__st_wstrb1 = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_cpu__DOT__st_wstrb2 = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_cpu__DOT__st_wdata1 = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__st_wdata2 = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__st_cross = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__amo_addr = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__amo_rs2 = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__amo_data = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__amo_funct5 = VL_RAND_RESET_I(5);
    vlSelf->soc__DOT__u_cpu__DOT__lr_valid = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__lr_addr = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__sc_ok_r = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__ld_cross = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__state = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_cpu__DOT__is_lui = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_auipc = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_jal = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_jalr = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_branch = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_load = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_store = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_opimm = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_op = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_amo = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_mret = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__is_csr_op = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__exc_any = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__branch_taken = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__ctrl_next_pc = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__ld_size_c = VL_RAND_RESET_I(2);
    vlSelf->soc__DOT__u_cpu__DOT__ld_unsigned_c = VL_RAND_RESET_I(1);
    vlSelf->soc__DOT__u_cpu__DOT__ld_result = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__st_size_c = VL_RAND_RESET_I(2);
    vlSelf->soc__DOT__u_cpu__DOT__st_A_c = VL_RAND_RESET_I(32);
    vlSelf->soc__DOT__u_cpu__DOT__st_n1_c = VL_RAND_RESET_I(3);
    vlSelf->soc__DOT__u_cpu__DOT__st_n2_c = VL_RAND_RESET_I(3);
    vlSelf->soc__DOT__u_cpu__DOT__mask1_lut = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_cpu__DOT__mask2_lut = VL_RAND_RESET_I(4);
    vlSelf->soc__DOT__u_cpu__DOT____VdfgExtracted_h65d21da4__0 = VL_RAND_RESET_I(32);
    vlSelf->__Vtrigprevexpr___TOP__clk__0 = VL_RAND_RESET_I(1);
}
