// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vsoc.h for the primary calling header

#include "Vsoc__pch.h"
#include "Vsoc___024root.h"

VL_INLINE_OPT void Vsoc___024root___ico_sequent__TOP__0(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___ico_sequent__TOP__0\n"); );
    // Body
    vlSelf->dbg_rdata = vlSelf->soc__DOT__ram[(0x7fffffU 
                                               & (vlSelf->dbg_addr 
                                                  >> 2U))];
    vlSelf->soc__DOT__u_uart__DOT__rx_push_ext = ((IData)(vlSelf->rx_stb_in) 
                                                  & (0x10U 
                                                     != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count)));
}

void Vsoc___024root___eval_ico(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_ico\n"); );
    // Body
    if ((1ULL & vlSelf->__VicoTriggered.word(0U))) {
        Vsoc___024root___ico_sequent__TOP__0(vlSelf);
    }
}

void Vsoc___024root___eval_triggers__ico(Vsoc___024root* vlSelf);

bool Vsoc___024root___eval_phase__ico(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_phase__ico\n"); );
    // Init
    CData/*0:0*/ __VicoExecute;
    // Body
    Vsoc___024root___eval_triggers__ico(vlSelf);
    __VicoExecute = vlSelf->__VicoTriggered.any();
    if (__VicoExecute) {
        Vsoc___024root___eval_ico(vlSelf);
    }
    return (__VicoExecute);
}

void Vsoc___024root___eval_act(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_act\n"); );
}

extern const VlUnpacked<CData/*0:0*/, 4096> Vsoc__ConstPool__TABLE_hb7a70c8b_0;
extern const VlUnpacked<CData/*3:0*/, 8> Vsoc__ConstPool__TABLE_hed1b09a9_0;

VL_INLINE_OPT void Vsoc___024root___nba_sequent__TOP__0(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___nba_sequent__TOP__0\n"); );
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
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__0__cause;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__0__cause = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__0__epc_val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__0__epc_val = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__1__cause;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__1__cause = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__1__epc_val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__1__epc_val = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__2__cause;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__2__cause = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__2__epc_val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__2__epc_val = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__3__cause;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__3__cause = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__3__epc_val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__3__epc_val = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__4__epc_val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__4__epc_val = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__5__epc_val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__5__epc_val = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__6__epc_val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__6__epc_val = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__7__epc_val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__7__epc_val = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__7__val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__7__val = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__8__cause;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__8__cause = 0;
    IData/*31:0*/ __Vtask_soc__DOT__u_cpu__DOT__take_trap__8__epc_val;
    __Vtask_soc__DOT__u_cpu__DOT__take_trap__8__epc_val = 0;
    SData/*11:0*/ __Vtableidx1;
    __Vtableidx1 = 0;
    CData/*2:0*/ __Vtableidx2;
    __Vtableidx2 = 0;
    CData/*2:0*/ __Vtableidx3;
    __Vtableidx3 = 0;
    IData/*22:0*/ __Vdlyvdim0__soc__DOT__ram__v0;
    __Vdlyvdim0__soc__DOT__ram__v0 = 0;
    CData/*4:0*/ __Vdlyvlsb__soc__DOT__ram__v0;
    __Vdlyvlsb__soc__DOT__ram__v0 = 0;
    CData/*7:0*/ __Vdlyvval__soc__DOT__ram__v0;
    __Vdlyvval__soc__DOT__ram__v0 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__ram__v0;
    __Vdlyvset__soc__DOT__ram__v0 = 0;
    IData/*22:0*/ __Vdlyvdim0__soc__DOT__ram__v1;
    __Vdlyvdim0__soc__DOT__ram__v1 = 0;
    CData/*4:0*/ __Vdlyvlsb__soc__DOT__ram__v1;
    __Vdlyvlsb__soc__DOT__ram__v1 = 0;
    CData/*7:0*/ __Vdlyvval__soc__DOT__ram__v1;
    __Vdlyvval__soc__DOT__ram__v1 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__ram__v1;
    __Vdlyvset__soc__DOT__ram__v1 = 0;
    IData/*22:0*/ __Vdlyvdim0__soc__DOT__ram__v2;
    __Vdlyvdim0__soc__DOT__ram__v2 = 0;
    CData/*4:0*/ __Vdlyvlsb__soc__DOT__ram__v2;
    __Vdlyvlsb__soc__DOT__ram__v2 = 0;
    CData/*7:0*/ __Vdlyvval__soc__DOT__ram__v2;
    __Vdlyvval__soc__DOT__ram__v2 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__ram__v2;
    __Vdlyvset__soc__DOT__ram__v2 = 0;
    IData/*22:0*/ __Vdlyvdim0__soc__DOT__ram__v3;
    __Vdlyvdim0__soc__DOT__ram__v3 = 0;
    CData/*4:0*/ __Vdlyvlsb__soc__DOT__ram__v3;
    __Vdlyvlsb__soc__DOT__ram__v3 = 0;
    CData/*7:0*/ __Vdlyvval__soc__DOT__ram__v3;
    __Vdlyvval__soc__DOT__ram__v3 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__ram__v3;
    __Vdlyvset__soc__DOT__ram__v3 = 0;
    IData/*22:0*/ __Vdlyvdim0__soc__DOT__ram__v4;
    __Vdlyvdim0__soc__DOT__ram__v4 = 0;
    IData/*31:0*/ __Vdlyvval__soc__DOT__ram__v4;
    __Vdlyvval__soc__DOT__ram__v4 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__ram__v4;
    __Vdlyvset__soc__DOT__ram__v4 = 0;
    SData/*15:0*/ __Vdly__soc__DOT__u_clint__DOT__tick_div;
    __Vdly__soc__DOT__u_clint__DOT__tick_div = 0;
    CData/*4:0*/ __Vdlyvdim0__soc__DOT__u_plic__DOT__priority_reg__v0;
    __Vdlyvdim0__soc__DOT__u_plic__DOT__priority_reg__v0 = 0;
    IData/*31:0*/ __Vdlyvval__soc__DOT__u_plic__DOT__priority_reg__v0;
    __Vdlyvval__soc__DOT__u_plic__DOT__priority_reg__v0 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v0;
    __Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v0 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v1;
    __Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v1 = 0;
    CData/*3:0*/ __Vdly__soc__DOT__u_uart__DOT__rx_head;
    __Vdly__soc__DOT__u_uart__DOT__rx_head = 0;
    CData/*3:0*/ __Vdlyvdim0__soc__DOT__u_uart__DOT__rxf__v0;
    __Vdlyvdim0__soc__DOT__u_uart__DOT__rxf__v0 = 0;
    CData/*7:0*/ __Vdlyvval__soc__DOT__u_uart__DOT__rxf__v0;
    __Vdlyvval__soc__DOT__u_uart__DOT__rxf__v0 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_uart__DOT__rxf__v0;
    __Vdlyvset__soc__DOT__u_uart__DOT__rxf__v0 = 0;
    CData/*3:0*/ __Vdlyvdim0__soc__DOT__u_uart__DOT__rxf__v1;
    __Vdlyvdim0__soc__DOT__u_uart__DOT__rxf__v1 = 0;
    CData/*7:0*/ __Vdlyvval__soc__DOT__u_uart__DOT__rxf__v1;
    __Vdlyvval__soc__DOT__u_uart__DOT__rxf__v1 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_uart__DOT__rxf__v1;
    __Vdlyvset__soc__DOT__u_uart__DOT__rxf__v1 = 0;
    CData/*3:0*/ __Vdly__soc__DOT__u_uart__DOT__rx_tail;
    __Vdly__soc__DOT__u_uart__DOT__rx_tail = 0;
    CData/*3:0*/ __Vdly__soc__DOT__u_uart__DOT__tx_head;
    __Vdly__soc__DOT__u_uart__DOT__tx_head = 0;
    CData/*3:0*/ __Vdlyvdim0__soc__DOT__u_uart__DOT__txf__v0;
    __Vdlyvdim0__soc__DOT__u_uart__DOT__txf__v0 = 0;
    CData/*7:0*/ __Vdlyvval__soc__DOT__u_uart__DOT__txf__v0;
    __Vdlyvval__soc__DOT__u_uart__DOT__txf__v0 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_uart__DOT__txf__v0;
    __Vdlyvset__soc__DOT__u_uart__DOT__txf__v0 = 0;
    CData/*3:0*/ __Vdly__soc__DOT__u_uart__DOT__tx_tail;
    __Vdly__soc__DOT__u_uart__DOT__tx_tail = 0;
    CData/*3:0*/ __Vdly__soc__DOT__u_cpu__DOT__state;
    __Vdly__soc__DOT__u_cpu__DOT__state = 0;
    IData/*31:0*/ __Vdly__soc__DOT__u_cpu__DOT__pc;
    __Vdly__soc__DOT__u_cpu__DOT__pc = 0;
    QData/*63:0*/ __Vdly__soc__DOT__u_cpu__DOT__instret_cnt;
    __Vdly__soc__DOT__u_cpu__DOT__instret_cnt = 0;
    CData/*4:0*/ __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v0;
    __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v0 = 0;
    IData/*31:0*/ __Vdlyvval__soc__DOT__u_cpu__DOT__x__v0;
    __Vdlyvval__soc__DOT__u_cpu__DOT__x__v0 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_cpu__DOT__x__v0;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v0 = 0;
    IData/*31:0*/ __Vdly__soc__DOT__u_cpu__DOT__mepc;
    __Vdly__soc__DOT__u_cpu__DOT__mepc = 0;
    CData/*1:0*/ __Vdly__soc__DOT__u_cpu__DOT__priv_mode;
    __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 0;
    CData/*4:0*/ __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v1;
    __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v1 = 0;
    IData/*31:0*/ __Vdlyvval__soc__DOT__u_cpu__DOT__x__v1;
    __Vdlyvval__soc__DOT__u_cpu__DOT__x__v1 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_cpu__DOT__x__v1;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v1 = 0;
    CData/*4:0*/ __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v2;
    __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v2 = 0;
    IData/*31:0*/ __Vdlyvval__soc__DOT__u_cpu__DOT__x__v2;
    __Vdlyvval__soc__DOT__u_cpu__DOT__x__v2 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_cpu__DOT__x__v2;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v2 = 0;
    CData/*4:0*/ __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v3;
    __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v3 = 0;
    IData/*31:0*/ __Vdlyvval__soc__DOT__u_cpu__DOT__x__v3;
    __Vdlyvval__soc__DOT__u_cpu__DOT__x__v3 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_cpu__DOT__x__v3;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v3 = 0;
    CData/*4:0*/ __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v4;
    __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v4 = 0;
    IData/*31:0*/ __Vdlyvval__soc__DOT__u_cpu__DOT__x__v4;
    __Vdlyvval__soc__DOT__u_cpu__DOT__x__v4 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_cpu__DOT__x__v4;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v4 = 0;
    IData/*31:0*/ __Vdly__soc__DOT__u_cpu__DOT__mtvec;
    __Vdly__soc__DOT__u_cpu__DOT__mtvec = 0;
    CData/*0:0*/ __Vdly__soc__DOT__u_cpu__DOT__lr_valid;
    __Vdly__soc__DOT__u_cpu__DOT__lr_valid = 0;
    IData/*31:0*/ __Vdly__soc__DOT__u_cpu__DOT__lr_addr;
    __Vdly__soc__DOT__u_cpu__DOT__lr_addr = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_cpu__DOT__x__v5;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v5 = 0;
    CData/*0:0*/ __Vdlyvset__soc__DOT__u_cpu__DOT__x__v6;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v6 = 0;
    IData/*31:0*/ __Vdlyvval__soc__DOT__u_cpu__DOT__x__v15;
    __Vdlyvval__soc__DOT__u_cpu__DOT__x__v15 = 0;
    IData/*31:0*/ __Vdlyvval__soc__DOT__u_cpu__DOT__x__v16;
    __Vdlyvval__soc__DOT__u_cpu__DOT__x__v16 = 0;
    // Body
    __Vdly__soc__DOT__u_uart__DOT__tx_tail = vlSelf->soc__DOT__u_uart__DOT__tx_tail;
    __Vdly__soc__DOT__u_uart__DOT__rx_tail = vlSelf->soc__DOT__u_uart__DOT__rx_tail;
    __Vdly__soc__DOT__u_uart__DOT__tx_head = vlSelf->soc__DOT__u_uart__DOT__tx_head;
    __Vdlyvset__soc__DOT__u_uart__DOT__txf__v0 = 0U;
    __Vdly__soc__DOT__u_clint__DOT__tick_div = vlSelf->soc__DOT__u_clint__DOT__tick_div;
    __Vdly__soc__DOT__u_uart__DOT__rx_head = vlSelf->soc__DOT__u_uart__DOT__rx_head;
    __Vdlyvset__soc__DOT__u_uart__DOT__rxf__v0 = 0U;
    __Vdlyvset__soc__DOT__u_uart__DOT__rxf__v1 = 0U;
    __Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v0 = 0U;
    __Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v1 = 0U;
    __Vdlyvset__soc__DOT__ram__v0 = 0U;
    __Vdlyvset__soc__DOT__ram__v1 = 0U;
    __Vdlyvset__soc__DOT__ram__v2 = 0U;
    __Vdlyvset__soc__DOT__ram__v3 = 0U;
    __Vdlyvset__soc__DOT__ram__v4 = 0U;
    __Vdly__soc__DOT__u_cpu__DOT__lr_addr = vlSelf->soc__DOT__u_cpu__DOT__lr_addr;
    __Vdly__soc__DOT__u_cpu__DOT__lr_valid = vlSelf->soc__DOT__u_cpu__DOT__lr_valid;
    __Vdly__soc__DOT__u_cpu__DOT__mtvec = vlSelf->soc__DOT__u_cpu__DOT__mtvec;
    __Vdly__soc__DOT__u_cpu__DOT__mepc = vlSelf->soc__DOT__u_cpu__DOT__mepc;
    __Vdly__soc__DOT__u_cpu__DOT__instret_cnt = vlSelf->soc__DOT__u_cpu__DOT__instret_cnt;
    __Vdly__soc__DOT__u_cpu__DOT__priv_mode = vlSelf->soc__DOT__u_cpu__DOT__priv_mode;
    __Vdly__soc__DOT__u_cpu__DOT__pc = vlSelf->soc__DOT__u_cpu__DOT__pc;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v0 = 0U;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v1 = 0U;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v2 = 0U;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v3 = 0U;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v4 = 0U;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v5 = 0U;
    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v6 = 0U;
    __Vdly__soc__DOT__u_cpu__DOT__state = vlSelf->soc__DOT__u_cpu__DOT__state;
    if (vlSelf->rst_n) {
        if (vlSelf->soc__DOT__u_uart__DOT__fcr_clr_tx) {
            __Vdly__soc__DOT__u_uart__DOT__tx_tail = 0U;
            __Vdly__soc__DOT__u_uart__DOT__tx_head = 0U;
            vlSelf->soc__DOT__u_uart__DOT__tx_count = 0U;
        } else {
            if (vlSelf->tx_stb_out) {
                __Vdly__soc__DOT__u_uart__DOT__tx_tail 
                    = (0xfU & ((IData)(1U) + (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_tail)));
            }
            if (vlSelf->soc__DOT__u_uart__DOT__thr_push) {
                __Vdlyvval__soc__DOT__u_uart__DOT__txf__v0 
                    = (0xffU & vlSelf->soc__DOT__mem_wdata);
                __Vdlyvset__soc__DOT__u_uart__DOT__txf__v0 = 1U;
                __Vdlyvdim0__soc__DOT__u_uart__DOT__txf__v0 
                    = vlSelf->soc__DOT__u_uart__DOT__tx_head;
                __Vdly__soc__DOT__u_uart__DOT__tx_head 
                    = (0xfU & ((IData)(1U) + (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_head)));
            }
            vlSelf->soc__DOT__u_uart__DOT__tx_count 
                = (0x1fU & (((IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count) 
                             + (IData)(vlSelf->soc__DOT__u_uart__DOT__thr_push)) 
                            - (IData)(vlSelf->tx_stb_out)));
        }
        vlSelf->soc__DOT__u_cpu__DOT__cycle_cnt = (1ULL 
                                                   + vlSelf->soc__DOT__u_cpu__DOT__cycle_cnt);
        if (vlSelf->soc__DOT__u_uart__DOT__fcr_clr_rx) {
            __Vdly__soc__DOT__u_uart__DOT__rx_tail = 0U;
            __Vdly__soc__DOT__u_uart__DOT__rx_head = 0U;
            vlSelf->soc__DOT__u_uart__DOT__rx_count = 0U;
        } else {
            if (vlSelf->soc__DOT__u_uart__DOT__rbr_pop) {
                __Vdly__soc__DOT__u_uart__DOT__rx_tail 
                    = (0xfU & ((IData)(1U) + (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_tail)));
            }
            if (vlSelf->soc__DOT__u_uart__DOT__rx_push_ext) {
                __Vdlyvval__soc__DOT__u_uart__DOT__rxf__v0 
                    = vlSelf->rx_byte_in;
                __Vdlyvset__soc__DOT__u_uart__DOT__rxf__v0 = 1U;
                __Vdlyvdim0__soc__DOT__u_uart__DOT__rxf__v0 
                    = vlSelf->soc__DOT__u_uart__DOT__rx_head;
                __Vdly__soc__DOT__u_uart__DOT__rx_head 
                    = (0xfU & ((IData)(1U) + (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_head)));
            }
            if (((IData)(vlSelf->soc__DOT__u_uart__DOT__rx_push_lp) 
                 & (~ (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_push_ext)))) {
                __Vdlyvval__soc__DOT__u_uart__DOT__rxf__v1 
                    = (0xffU & vlSelf->soc__DOT__mem_wdata);
                __Vdlyvset__soc__DOT__u_uart__DOT__rxf__v1 = 1U;
                __Vdlyvdim0__soc__DOT__u_uart__DOT__rxf__v1 
                    = vlSelf->soc__DOT__u_uart__DOT__rx_head;
                __Vdly__soc__DOT__u_uart__DOT__rx_head 
                    = (0xfU & ((IData)(1U) + (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_head)));
            }
            vlSelf->soc__DOT__u_uart__DOT__rx_count 
                = (0x1fU & (((IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count) 
                             + ((IData)(vlSelf->soc__DOT__u_uart__DOT__rx_push_ext) 
                                | (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_push_lp))) 
                            - (IData)(vlSelf->soc__DOT__u_uart__DOT__rbr_pop)));
        }
        if ((0x63fU == (IData)(vlSelf->soc__DOT__u_clint__DOT__tick_div))) {
            vlSelf->soc__DOT__u_clint__DOT__mtime_cnt 
                = (1ULL + vlSelf->soc__DOT__u_clint__DOT__mtime_cnt);
            __Vdly__soc__DOT__u_clint__DOT__tick_div = 0U;
        } else {
            __Vdly__soc__DOT__u_clint__DOT__tick_div 
                = (0xffffU & ((IData)(1U) + (IData)(vlSelf->soc__DOT__u_clint__DOT__tick_div)));
        }
        if (vlSelf->soc__DOT__u_plic__DOT__bus_wr) {
            if ((0x80U > (0x3fffffU & vlSelf->soc__DOT__mem_addr))) {
                __Vdlyvval__soc__DOT__u_plic__DOT__priority_reg__v0 
                    = vlSelf->soc__DOT__mem_wdata;
                __Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v0 = 1U;
                __Vdlyvdim0__soc__DOT__u_plic__DOT__priority_reg__v0 
                    = (0x1fU & (vlSelf->soc__DOT__mem_addr 
                                >> 2U));
            }
            if ((0x80U <= (0x3fffffU & vlSelf->soc__DOT__mem_addr))) {
                if (((IData)(vlSelf->soc__DOT__u_plic__DOT__is_enable) 
                     & (0U == (0xfcU & vlSelf->soc__DOT__mem_addr)))) {
                    vlSelf->soc__DOT__u_plic__DOT__enable_reg 
                        = vlSelf->soc__DOT__mem_wdata;
                }
                if ((1U & (~ ((IData)(vlSelf->soc__DOT__u_plic__DOT__is_enable) 
                              & (0U == (0xfcU & vlSelf->soc__DOT__mem_addr)))))) {
                    if (vlSelf->soc__DOT__u_plic__DOT__is_thresh) {
                        vlSelf->soc__DOT__u_plic__DOT__threshold_reg 
                            = vlSelf->soc__DOT__mem_wdata;
                    }
                }
            }
        }
        if ((((IData)(vlSelf->soc__DOT__u_plic__DOT__mem_rvalid) 
              & (IData)(vlSelf->soc__DOT__u_plic__DOT__is_claim)) 
             & (0U != (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id)))) {
            vlSelf->soc__DOT__u_plic__DOT__in_service 
                = (vlSelf->soc__DOT__u_plic__DOT__in_service 
                   | (0xffffffffULL & ((IData)(1U) 
                                       << (IData)(vlSelf->soc__DOT__u_plic__DOT__claim_id))));
        }
        if (((IData)(vlSelf->soc__DOT__u_plic__DOT__bus_wr) 
             & ((IData)(vlSelf->soc__DOT__u_plic__DOT__is_claim) 
                & ((0U != vlSelf->soc__DOT__mem_wdata) 
                   & (0x20U > vlSelf->soc__DOT__mem_wdata))))) {
            vlSelf->soc__DOT__u_plic__DOT__in_service 
                = ((~ ((IData)(1U) << (0x1fU & vlSelf->soc__DOT__mem_wdata))) 
                   & vlSelf->soc__DOT__u_plic__DOT__in_service);
        }
        if (((IData)(vlSelf->soc__DOT__u_uart__DOT__bus_wr) 
             & (IData)(vlSelf->soc__DOT__mem_wstrb))) {
            if ((4U & vlSelf->soc__DOT__mem_addr)) {
                vlSelf->soc__DOT__u_uart__DOT__mcr 
                    = (0xffU & vlSelf->soc__DOT__mem_wdata);
            }
            if ((1U & (~ (vlSelf->soc__DOT__mem_addr 
                          >> 2U)))) {
                if ((0x80U & (IData)(vlSelf->soc__DOT__u_uart__DOT__lcr))) {
                    vlSelf->soc__DOT__u_uart__DOT__dll_lo 
                        = (0xffU & vlSelf->soc__DOT__mem_wdata);
                }
            }
        }
        if (((IData)(vlSelf->soc__DOT__u_uart__DOT__bus_wr) 
             & ((IData)(vlSelf->soc__DOT__mem_wstrb) 
                >> 2U))) {
            if ((1U & (~ (vlSelf->soc__DOT__mem_addr 
                          >> 2U)))) {
                if (((IData)(vlSelf->soc__DOT__u_uart__DOT__wr_r2) 
                     & (vlSelf->soc__DOT__mem_wdata 
                        >> 0x10U))) {
                    vlSelf->soc__DOT__u_uart__DOT__fifo_en = 1U;
                }
            }
        }
        if (((((IData)(vlSelf->soc__DOT__mem_req) & (IData)(vlSelf->soc__DOT__mem_we)) 
              & (0x4000U == (vlSelf->soc__DOT__mem_addr 
                             >> 0x10U))) & (0x55555555U 
                                            == vlSelf->soc__DOT__mem_wdata))) {
            vlSelf->soc__DOT__sim_finish_reg = 1U;
        }
        if ((((IData)(vlSelf->soc__DOT__mem_req) & (IData)(vlSelf->soc__DOT__mem_we)) 
             & (0x200U == (vlSelf->soc__DOT__mem_addr 
                           >> 0x10U)))) {
            if ((0U != (0xffffU & vlSelf->soc__DOT__mem_addr))) {
                if ((0x4000U == (0xffffU & vlSelf->soc__DOT__mem_addr))) {
                    vlSelf->soc__DOT__u_clint__DOT__mtimecmp 
                        = ((0xffffffff00000000ULL & vlSelf->soc__DOT__u_clint__DOT__mtimecmp) 
                           | (IData)((IData)(vlSelf->soc__DOT__mem_wdata)));
                } else if ((0x4004U == (0xffffU & vlSelf->soc__DOT__mem_addr))) {
                    vlSelf->soc__DOT__u_clint__DOT__mtimecmp 
                        = ((0xffffffffULL & vlSelf->soc__DOT__u_clint__DOT__mtimecmp) 
                           | ((QData)((IData)(vlSelf->soc__DOT__mem_wdata)) 
                              << 0x20U));
                }
            }
            if ((0U == (0xffffU & vlSelf->soc__DOT__mem_addr))) {
                vlSelf->soc__DOT__u_clint__DOT__msip_reg 
                    = ((0xffffff00U & vlSelf->soc__DOT__u_clint__DOT__msip_reg) 
                       | (0xffU & vlSelf->soc__DOT__mem_wdata));
            }
        }
        if (((IData)(vlSelf->soc__DOT__u_uart__DOT__bus_wr) 
             & ((IData)(vlSelf->soc__DOT__mem_wstrb) 
                >> 1U))) {
            if ((1U & (~ (vlSelf->soc__DOT__mem_addr 
                          >> 2U)))) {
                if ((0x80U & (IData)(vlSelf->soc__DOT__u_uart__DOT__lcr))) {
                    vlSelf->soc__DOT__u_uart__DOT__dll_hi 
                        = (0xffU & (vlSelf->soc__DOT__mem_wdata 
                                    >> 8U));
                }
                if ((1U & (~ ((IData)(vlSelf->soc__DOT__u_uart__DOT__lcr) 
                              >> 7U)))) {
                    vlSelf->soc__DOT__u_uart__DOT__ier 
                        = (0xfU & (vlSelf->soc__DOT__mem_wdata 
                                   >> 8U));
                }
            }
        }
        if (((IData)(vlSelf->soc__DOT__u_uart__DOT__bus_wr) 
             & ((IData)(vlSelf->soc__DOT__mem_wstrb) 
                >> 3U))) {
            if ((4U & vlSelf->soc__DOT__mem_addr)) {
                vlSelf->soc__DOT__u_uart__DOT__scr 
                    = (vlSelf->soc__DOT__mem_wdata 
                       >> 0x18U);
            }
            if ((1U & (~ (vlSelf->soc__DOT__mem_addr 
                          >> 2U)))) {
                vlSelf->soc__DOT__u_uart__DOT__lcr 
                    = (vlSelf->soc__DOT__mem_wdata 
                       >> 0x18U);
            }
        }
        if ((8U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
            if ((4U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
                __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
            } else if ((2U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
                if ((1U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                } else {
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                    __Vdly__soc__DOT__u_cpu__DOT__instret_cnt 
                        = (1ULL + vlSelf->soc__DOT__u_cpu__DOT__instret_cnt);
                    if ((0U != (IData)(vlSelf->soc__DOT__u_cpu__DOT__rd))) {
                        __Vdlyvval__soc__DOT__u_cpu__DOT__x__v0 
                            = ((3U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                ? ((IData)(vlSelf->soc__DOT__u_cpu__DOT__sc_ok_r)
                                    ? 0U : 1U) : vlSelf->soc__DOT__u_cpu__DOT__amo_data);
                        __Vdlyvset__soc__DOT__u_cpu__DOT__x__v0 = 1U;
                        __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v0 
                            = vlSelf->soc__DOT__u_cpu__DOT__rd;
                    }
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    if (vlSelf->soc__DOT__u_cpu__DOT__irq_taken) {
                        __Vtask_soc__DOT__u_cpu__DOT__take_trap__0__epc_val 
                            = ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                        __Vtask_soc__DOT__u_cpu__DOT__take_trap__0__cause 
                            = (0x80000000U | (IData)(vlSelf->soc__DOT__u_cpu__DOT__irq_cause));
                        __Vdly__soc__DOT__u_cpu__DOT__mepc 
                            = __Vtask_soc__DOT__u_cpu__DOT__take_trap__0__epc_val;
                        vlSelf->soc__DOT__u_cpu__DOT__mcause 
                            = __Vtask_soc__DOT__u_cpu__DOT__take_trap__0__cause;
                        vlSelf->soc__DOT__u_cpu__DOT__mtval = 0U;
                        vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                            = (0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                        __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                        vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                            = ((0xffffff7fU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                               | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE) 
                                  << 7U));
                        __Vdly__soc__DOT__u_cpu__DOT__pc 
                            = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__mtvec);
                        vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                            = ((0xffffe7ffU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                               | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode) 
                                  << 0xbU));
                        __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
                    }
                }
            } else if ((1U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
                __Vdly__soc__DOT__u_cpu__DOT__state = 0xaU;
            } else {
                vlSelf->soc__DOT__u_cpu__DOT__amo_data 
                    = vlSelf->soc__DOT__mem_rdata;
                __Vdly__soc__DOT__u_cpu__DOT__state 
                    = ((2U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                        ? 0xaU : (((3U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5)) 
                                   & (~ (IData)(vlSelf->soc__DOT__u_cpu__DOT__sc_ok_r)))
                                   ? 0xaU : 9U));
            }
        } else if ((4U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
            if ((2U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
                if ((1U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
                    __Vdly__soc__DOT__u_cpu__DOT__instret_cnt 
                        = (1ULL + vlSelf->soc__DOT__u_cpu__DOT__instret_cnt);
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    if (vlSelf->soc__DOT__u_cpu__DOT__irq_taken) {
                        __Vtask_soc__DOT__u_cpu__DOT__take_trap__1__epc_val 
                            = ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                        __Vtask_soc__DOT__u_cpu__DOT__take_trap__1__cause 
                            = (0x80000000U | (IData)(vlSelf->soc__DOT__u_cpu__DOT__irq_cause));
                        __Vdly__soc__DOT__u_cpu__DOT__mepc 
                            = __Vtask_soc__DOT__u_cpu__DOT__take_trap__1__epc_val;
                        vlSelf->soc__DOT__u_cpu__DOT__mcause 
                            = __Vtask_soc__DOT__u_cpu__DOT__take_trap__1__cause;
                        vlSelf->soc__DOT__u_cpu__DOT__mtval = 0U;
                        vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                            = (0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                        __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                        vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                            = ((0xffffff7fU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                               | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE) 
                                  << 7U));
                        __Vdly__soc__DOT__u_cpu__DOT__pc 
                            = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__mtvec);
                        vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                            = ((0xffffe7ffU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                               | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode) 
                                  << 0xbU));
                        __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
                    }
                } else if (vlSelf->soc__DOT__u_cpu__DOT__st_cross) {
                    __Vdly__soc__DOT__u_cpu__DOT__state = 7U;
                } else {
                    __Vdly__soc__DOT__u_cpu__DOT__instret_cnt 
                        = (1ULL + vlSelf->soc__DOT__u_cpu__DOT__instret_cnt);
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    if (vlSelf->soc__DOT__u_cpu__DOT__irq_taken) {
                        __Vtask_soc__DOT__u_cpu__DOT__take_trap__2__epc_val 
                            = ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                        __Vtask_soc__DOT__u_cpu__DOT__take_trap__2__cause 
                            = (0x80000000U | (IData)(vlSelf->soc__DOT__u_cpu__DOT__irq_cause));
                        __Vdly__soc__DOT__u_cpu__DOT__mepc 
                            = __Vtask_soc__DOT__u_cpu__DOT__take_trap__2__epc_val;
                        vlSelf->soc__DOT__u_cpu__DOT__mcause 
                            = __Vtask_soc__DOT__u_cpu__DOT__take_trap__2__cause;
                        vlSelf->soc__DOT__u_cpu__DOT__mtval = 0U;
                        vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                            = (0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                        __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                        vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                            = ((0xffffff7fU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                               | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE) 
                                  << 7U));
                        __Vdly__soc__DOT__u_cpu__DOT__pc 
                            = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__mtvec);
                        vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                            = ((0xffffe7ffU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                               | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode) 
                                  << 0xbU));
                        __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
                    }
                }
            } else if ((1U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
                __Vdly__soc__DOT__u_cpu__DOT__instret_cnt 
                    = (1ULL + vlSelf->soc__DOT__u_cpu__DOT__instret_cnt);
                if ((0U != (IData)(vlSelf->soc__DOT__u_cpu__DOT__rd))) {
                    __Vdlyvval__soc__DOT__u_cpu__DOT__x__v1 
                        = vlSelf->soc__DOT__u_cpu__DOT__ld_result;
                    __Vdlyvset__soc__DOT__u_cpu__DOT__x__v1 = 1U;
                    __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v1 
                        = vlSelf->soc__DOT__u_cpu__DOT__rd;
                }
                __Vdly__soc__DOT__u_cpu__DOT__pc = 
                    ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                if (vlSelf->soc__DOT__u_cpu__DOT__irq_taken) {
                    __Vtask_soc__DOT__u_cpu__DOT__take_trap__3__epc_val 
                        = ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                    __Vtask_soc__DOT__u_cpu__DOT__take_trap__3__cause 
                        = (0x80000000U | (IData)(vlSelf->soc__DOT__u_cpu__DOT__irq_cause));
                    __Vdly__soc__DOT__u_cpu__DOT__mepc 
                        = __Vtask_soc__DOT__u_cpu__DOT__take_trap__3__epc_val;
                    vlSelf->soc__DOT__u_cpu__DOT__mcause 
                        = __Vtask_soc__DOT__u_cpu__DOT__take_trap__3__cause;
                    vlSelf->soc__DOT__u_cpu__DOT__mtval = 0U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = (0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffff7fU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE) 
                              << 7U));
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__mtvec);
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffe7ffU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode) 
                              << 0xbU));
                    __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
                }
            } else {
                vlSelf->soc__DOT__u_cpu__DOT__ld_data2 
                    = vlSelf->soc__DOT__mem_rdata;
                __Vdly__soc__DOT__u_cpu__DOT__state = 5U;
            }
        } else if ((2U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
            if ((1U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
                vlSelf->soc__DOT__u_cpu__DOT__ld_data1 
                    = vlSelf->soc__DOT__mem_rdata;
                __Vdly__soc__DOT__u_cpu__DOT__state 
                    = ((IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_cross)
                        ? 4U : 5U);
            } else if (vlSelf->soc__DOT__u_cpu__DOT__exc_any) {
                if (vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_u) {
                    __Vtask_soc__DOT__u_cpu__DOT__take_trap__4__epc_val 
                        = vlSelf->soc__DOT__u_cpu__DOT__pc;
                    __Vdly__soc__DOT__u_cpu__DOT__mepc 
                        = __Vtask_soc__DOT__u_cpu__DOT__take_trap__4__epc_val;
                    vlSelf->soc__DOT__u_cpu__DOT__mcause = 8U;
                    vlSelf->soc__DOT__u_cpu__DOT__mtval = 0U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = (0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffff7fU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE) 
                              << 7U));
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__mtvec);
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffe7ffU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode) 
                              << 0xbU));
                    __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
                } else if (vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_m) {
                    __Vtask_soc__DOT__u_cpu__DOT__take_trap__5__epc_val 
                        = vlSelf->soc__DOT__u_cpu__DOT__pc;
                    __Vdly__soc__DOT__u_cpu__DOT__mepc 
                        = __Vtask_soc__DOT__u_cpu__DOT__take_trap__5__epc_val;
                    vlSelf->soc__DOT__u_cpu__DOT__mcause = 0xbU;
                    vlSelf->soc__DOT__u_cpu__DOT__mtval = 0U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = (0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffff7fU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE) 
                              << 7U));
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__mtvec);
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffe7ffU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode) 
                              << 0xbU));
                    __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
                } else if (vlSelf->soc__DOT__u_cpu__DOT__exc_ebreak) {
                    __Vtask_soc__DOT__u_cpu__DOT__take_trap__6__epc_val 
                        = vlSelf->soc__DOT__u_cpu__DOT__pc;
                    __Vdly__soc__DOT__u_cpu__DOT__mepc 
                        = __Vtask_soc__DOT__u_cpu__DOT__take_trap__6__epc_val;
                    vlSelf->soc__DOT__u_cpu__DOT__mcause = 3U;
                    vlSelf->soc__DOT__u_cpu__DOT__mtval = 0U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = (0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffff7fU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE) 
                              << 7U));
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__mtvec);
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffe7ffU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode) 
                              << 0xbU));
                    __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
                } else {
                    __Vtask_soc__DOT__u_cpu__DOT__take_trap__7__val 
                        = vlSelf->soc__DOT__u_cpu__DOT__instr;
                    __Vtask_soc__DOT__u_cpu__DOT__take_trap__7__epc_val 
                        = vlSelf->soc__DOT__u_cpu__DOT__pc;
                    __Vdly__soc__DOT__u_cpu__DOT__mepc 
                        = __Vtask_soc__DOT__u_cpu__DOT__take_trap__7__epc_val;
                    vlSelf->soc__DOT__u_cpu__DOT__mcause = 2U;
                    vlSelf->soc__DOT__u_cpu__DOT__mtval 
                        = __Vtask_soc__DOT__u_cpu__DOT__take_trap__7__val;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = (0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffff7fU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE) 
                              << 7U));
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__mtvec);
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffe7ffU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode) 
                              << 0xbU));
                    __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
                }
            } else {
                __Vdly__soc__DOT__u_cpu__DOT__instret_cnt 
                    = (1ULL + vlSelf->soc__DOT__u_cpu__DOT__instret_cnt);
                if (((((IData)(vlSelf->soc__DOT__u_cpu__DOT__is_lui) 
                       | (IData)(vlSelf->soc__DOT__u_cpu__DOT__is_auipc)) 
                      | (IData)(vlSelf->soc__DOT__u_cpu__DOT__is_opimm)) 
                     | (IData)(vlSelf->soc__DOT__u_cpu__DOT__is_op))) {
                    if ((0U != (IData)(vlSelf->soc__DOT__u_cpu__DOT__rd))) {
                        __Vdlyvval__soc__DOT__u_cpu__DOT__x__v2 
                            = ((IData)(vlSelf->soc__DOT__u_cpu__DOT__is_m_ext)
                                ? vlSelf->soc__DOT__u_cpu__DOT__mld_res
                                : vlSelf->soc__DOT__u_cpu__DOT__alu_res);
                        __Vdlyvset__soc__DOT__u_cpu__DOT__x__v2 = 1U;
                        __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v2 
                            = vlSelf->soc__DOT__u_cpu__DOT__rd;
                    }
                } else if (((IData)(vlSelf->soc__DOT__u_cpu__DOT__is_jal) 
                            | (IData)(vlSelf->soc__DOT__u_cpu__DOT__is_jalr))) {
                    if ((0U != (IData)(vlSelf->soc__DOT__u_cpu__DOT__rd))) {
                        __Vdlyvval__soc__DOT__u_cpu__DOT__x__v3 
                            = ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                        __Vdlyvset__soc__DOT__u_cpu__DOT__x__v3 = 1U;
                        __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v3 
                            = vlSelf->soc__DOT__u_cpu__DOT__rd;
                    }
                } else if (vlSelf->soc__DOT__u_cpu__DOT__is_csr_op) {
                    if ((0U != (IData)(vlSelf->soc__DOT__u_cpu__DOT__rd))) {
                        __Vdlyvval__soc__DOT__u_cpu__DOT__x__v4 
                            = vlSelf->soc__DOT__u_cpu__DOT__csr_rdata;
                        __Vdlyvset__soc__DOT__u_cpu__DOT__x__v4 = 1U;
                        __Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v4 
                            = vlSelf->soc__DOT__u_cpu__DOT__rd;
                    }
                    if (((IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_is_write) 
                         & (~ (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_is_ro)))) {
                        if (((((((((0x300U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr)) 
                                   | (0x302U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) 
                                  | (0x303U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) 
                                 | (0x304U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) 
                                | (0x305U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) 
                               | (0x306U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) 
                              | (0x340U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) 
                             | (0x341U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr)))) {
                            if ((0x300U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) {
                                vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                                    = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                            } else if ((0x302U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) {
                                vlSelf->soc__DOT__u_cpu__DOT__medeleg 
                                    = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                            } else if ((0x303U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) {
                                vlSelf->soc__DOT__u_cpu__DOT__mideleg 
                                    = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                            } else if ((0x304U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) {
                                vlSelf->soc__DOT__u_cpu__DOT__mie 
                                    = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                            } else if ((0x305U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) {
                                __Vdly__soc__DOT__u_cpu__DOT__mtvec 
                                    = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                            } else if ((0x306U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) {
                                vlSelf->soc__DOT__u_cpu__DOT__mcounteren 
                                    = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                            } else if ((0x340U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) {
                                vlSelf->soc__DOT__u_cpu__DOT__mscratch 
                                    = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                            } else {
                                __Vdly__soc__DOT__u_cpu__DOT__mepc 
                                    = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                            }
                        } else if ((0x342U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) {
                            vlSelf->soc__DOT__u_cpu__DOT__mcause 
                                = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                        } else if ((0x343U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__csr_addr))) {
                            vlSelf->soc__DOT__u_cpu__DOT__mtval 
                                = vlSelf->soc__DOT__u_cpu__DOT__csr_new;
                        }
                    }
                }
                if (vlSelf->soc__DOT__u_cpu__DOT__is_mret) {
                    __Vdly__soc__DOT__u_cpu__DOT__priv_mode 
                        = vlSelf->soc__DOT__u_cpu__DOT__mstatus_MPP;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MPIE) 
                              << 3U));
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = vlSelf->soc__DOT__u_cpu__DOT__mepc;
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = (0x80U | vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                } else if (vlSelf->soc__DOT__u_cpu__DOT__is_load) {
                    vlSelf->soc__DOT__u_cpu__DOT__ld_A 
                        = vlSelf->soc__DOT__u_cpu__DOT____VdfgExtracted_h65d21da4__0;
                    vlSelf->soc__DOT__u_cpu__DOT__ld_base 
                        = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT____VdfgExtracted_h65d21da4__0);
                    vlSelf->soc__DOT__u_cpu__DOT__ld_size 
                        = vlSelf->soc__DOT__u_cpu__DOT__ld_size_c;
                    vlSelf->soc__DOT__u_cpu__DOT__ld_unsigned 
                        = vlSelf->soc__DOT__u_cpu__DOT__ld_unsigned_c;
                    vlSelf->soc__DOT__u_cpu__DOT__ld_cross 
                        = (((2U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_size_c)) 
                            & (0U != (3U & vlSelf->soc__DOT__u_cpu__DOT____VdfgExtracted_h65d21da4__0))) 
                           | ((1U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_size_c)) 
                              & (3U == (3U & vlSelf->soc__DOT__u_cpu__DOT____VdfgExtracted_h65d21da4__0))));
                    __Vdly__soc__DOT__u_cpu__DOT__state = 3U;
                } else if (vlSelf->soc__DOT__u_cpu__DOT__is_store) {
                    if (((IData)(vlSelf->soc__DOT__u_cpu__DOT__lr_valid) 
                         & (((0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__st_A_c) 
                             == vlSelf->soc__DOT__u_cpu__DOT__lr_addr) 
                            | ((0xfffffffcU & ((vlSelf->soc__DOT__u_cpu__DOT__st_A_c 
                                                + ((IData)(1U) 
                                                   << (IData)(vlSelf->soc__DOT__u_cpu__DOT__st_size_c))) 
                                               - (IData)(1U))) 
                               == vlSelf->soc__DOT__u_cpu__DOT__lr_addr)))) {
                        __Vdly__soc__DOT__u_cpu__DOT__lr_valid = 0U;
                    }
                    vlSelf->soc__DOT__u_cpu__DOT__st_base 
                        = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__st_A_c);
                    vlSelf->soc__DOT__u_cpu__DOT__st_wstrb1 
                        = (0xfU & ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mask1_lut) 
                                   << (3U & vlSelf->soc__DOT__u_cpu__DOT__st_A_c)));
                    vlSelf->soc__DOT__u_cpu__DOT__st_wstrb2 
                        = vlSelf->soc__DOT__u_cpu__DOT__mask2_lut;
                    vlSelf->soc__DOT__u_cpu__DOT__st_wdata1 
                        = (vlSelf->soc__DOT__u_cpu__DOT__rs2_val 
                           << (0x18U & (vlSelf->soc__DOT__u_cpu__DOT__st_A_c 
                                        << 3U)));
                    vlSelf->soc__DOT__u_cpu__DOT__st_wdata2 
                        = VL_SHIFTR_III(32,32,6, vlSelf->soc__DOT__u_cpu__DOT__rs2_val, 
                                        ((IData)(vlSelf->soc__DOT__u_cpu__DOT__st_n1_c) 
                                         << 3U));
                    vlSelf->soc__DOT__u_cpu__DOT__st_cross 
                        = (0U != (IData)(vlSelf->soc__DOT__u_cpu__DOT__st_n2_c));
                    __Vdly__soc__DOT__u_cpu__DOT__state = 6U;
                } else if (vlSelf->soc__DOT__u_cpu__DOT__is_amo) {
                    __Vdly__soc__DOT__u_cpu__DOT__lr_valid = 0U;
                    vlSelf->soc__DOT__u_cpu__DOT__amo_addr 
                        = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__rs1_val);
                    vlSelf->soc__DOT__u_cpu__DOT__amo_rs2 
                        = vlSelf->soc__DOT__u_cpu__DOT__rs2_val;
                    vlSelf->soc__DOT__u_cpu__DOT__amo_funct5 
                        = (vlSelf->soc__DOT__u_cpu__DOT__instr 
                           >> 0x1bU);
                    if ((2U == (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                >> 0x1bU))) {
                        __Vdly__soc__DOT__u_cpu__DOT__lr_valid = 1U;
                        __Vdly__soc__DOT__u_cpu__DOT__lr_addr 
                            = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__rs1_val);
                    } else if ((3U == (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                       >> 0x1bU))) {
                        vlSelf->soc__DOT__u_cpu__DOT__sc_ok_r 
                            = ((IData)(vlSelf->soc__DOT__u_cpu__DOT__lr_valid) 
                               & (vlSelf->soc__DOT__u_cpu__DOT__lr_addr 
                                  == (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__rs1_val)));
                    }
                    __Vdly__soc__DOT__u_cpu__DOT__state = 8U;
                } else if (vlSelf->soc__DOT__u_cpu__DOT__is_jal) {
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = (vlSelf->soc__DOT__u_cpu__DOT__pc 
                           + vlSelf->soc__DOT__u_cpu__DOT__imm_j);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                } else if (vlSelf->soc__DOT__u_cpu__DOT__is_jalr) {
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = (0xfffffffeU & (vlSelf->soc__DOT__u_cpu__DOT__rs1_val 
                                          + vlSelf->soc__DOT__u_cpu__DOT__imm_i));
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                } else if (vlSelf->soc__DOT__u_cpu__DOT__is_branch) {
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = ((IData)(vlSelf->soc__DOT__u_cpu__DOT__branch_taken)
                            ? (vlSelf->soc__DOT__u_cpu__DOT__pc 
                               + vlSelf->soc__DOT__u_cpu__DOT__imm_b)
                            : ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc));
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                } else {
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = ((IData)(4U) + vlSelf->soc__DOT__u_cpu__DOT__pc);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                }
                if ((((IData)(vlSelf->soc__DOT__u_cpu__DOT__irq_taken) 
                      & (~ (((IData)(vlSelf->soc__DOT__u_cpu__DOT__is_load) 
                             | (IData)(vlSelf->soc__DOT__u_cpu__DOT__is_store)) 
                            | (IData)(vlSelf->soc__DOT__u_cpu__DOT__is_amo)))) 
                     & (~ (IData)(vlSelf->soc__DOT__u_cpu__DOT__is_mret)))) {
                    __Vtask_soc__DOT__u_cpu__DOT__take_trap__8__epc_val 
                        = vlSelf->soc__DOT__u_cpu__DOT__ctrl_next_pc;
                    __Vtask_soc__DOT__u_cpu__DOT__take_trap__8__cause 
                        = (0x80000000U | (IData)(vlSelf->soc__DOT__u_cpu__DOT__irq_cause));
                    __Vdly__soc__DOT__u_cpu__DOT__mepc 
                        = __Vtask_soc__DOT__u_cpu__DOT__take_trap__8__epc_val;
                    vlSelf->soc__DOT__u_cpu__DOT__mcause 
                        = __Vtask_soc__DOT__u_cpu__DOT__take_trap__8__cause;
                    vlSelf->soc__DOT__u_cpu__DOT__mtval = 0U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = (0xfffffff7U & vlSelf->soc__DOT__u_cpu__DOT__mstatus);
                    __Vdly__soc__DOT__u_cpu__DOT__pc 
                        = (0xfffffffcU & vlSelf->soc__DOT__u_cpu__DOT__mtvec);
                    __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffff7fU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE) 
                              << 7U));
                    vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                        = ((0xffffe7ffU & vlSelf->soc__DOT__u_cpu__DOT__mstatus) 
                           | ((IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode) 
                              << 0xbU));
                    __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
                }
            }
        } else if ((1U & (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))) {
            if (((~ (IData)(vlSelf->soc__DOT__mem_we)) 
                 & (IData)(vlSelf->soc__DOT__mem_req))) {
                vlSelf->soc__DOT__u_cpu__DOT__instr 
                    = vlSelf->soc__DOT__mem_rdata;
                __Vdly__soc__DOT__u_cpu__DOT__state = 2U;
            }
        } else {
            __Vdly__soc__DOT__u_cpu__DOT__state = 1U;
        }
    } else {
        __Vdly__soc__DOT__u_uart__DOT__tx_tail = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__cycle_cnt = 0ULL;
        __Vdly__soc__DOT__u_uart__DOT__rx_tail = 0U;
        __Vdly__soc__DOT__u_uart__DOT__tx_head = 0U;
        vlSelf->soc__DOT__u_clint__DOT__mtime_cnt = 0ULL;
        __Vdly__soc__DOT__u_clint__DOT__tick_div = 0U;
        __Vdly__soc__DOT__u_uart__DOT__rx_head = 0U;
        vlSelf->soc__DOT__u_uart__DOT__tx_count = 0U;
        vlSelf->soc__DOT__u_uart__DOT__rx_count = 0U;
        __Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v1 = 1U;
        vlSelf->soc__DOT__u_plic__DOT__in_service = 0U;
        vlSelf->soc__DOT__u_uart__DOT__scr = 0U;
        vlSelf->soc__DOT__u_uart__DOT__mcr = 0U;
        vlSelf->soc__DOT__u_uart__DOT__fifo_en = 0U;
        vlSelf->soc__DOT__u_plic__DOT__enable_reg = 0U;
        vlSelf->soc__DOT__u_plic__DOT__threshold_reg = 0U;
        vlSelf->soc__DOT__sim_finish_reg = 0U;
        vlSelf->soc__DOT__u_clint__DOT__mtimecmp = 0xffffffffffffffffULL;
        vlSelf->soc__DOT__u_clint__DOT__msip_reg = 0U;
        vlSelf->soc__DOT__u_uart__DOT__dll_lo = 0U;
        vlSelf->soc__DOT__u_uart__DOT__dll_hi = 0U;
        vlSelf->soc__DOT__u_uart__DOT__ier = 0U;
        __Vdly__soc__DOT__u_cpu__DOT__mepc = 0U;
        __Vdly__soc__DOT__u_cpu__DOT__priv_mode = 3U;
        __Vdly__soc__DOT__u_cpu__DOT__instret_cnt = 0ULL;
        __Vdly__soc__DOT__u_cpu__DOT__lr_valid = 0U;
        __Vdly__soc__DOT__u_cpu__DOT__lr_addr = 0U;
        __Vdlyvset__soc__DOT__u_cpu__DOT__x__v5 = 1U;
        __Vdly__soc__DOT__u_cpu__DOT__pc = 0x80000000U;
        __Vdly__soc__DOT__u_cpu__DOT__state = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__instr = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__mstatus = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__mie = 0U;
        __Vdly__soc__DOT__u_cpu__DOT__mtvec = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__mscratch = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__mcause = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__mtval = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__medeleg = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__mideleg = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__mcounteren = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__ld_A = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__ld_base = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__ld_size = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__ld_unsigned = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__ld_data1 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__ld_data2 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__ld_cross = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__st_base = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__st_wstrb1 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__st_wstrb2 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__st_wdata1 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__st_wdata2 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__st_cross = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__amo_addr = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__amo_rs2 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__amo_data = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__amo_funct5 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__sc_ok_r = 0U;
        __Vdlyvset__soc__DOT__u_cpu__DOT__x__v6 = 1U;
        __Vdlyvval__soc__DOT__u_cpu__DOT__x__v15 = vlSelf->boot_a0;
        __Vdlyvval__soc__DOT__u_cpu__DOT__x__v16 = vlSelf->boot_a1;
        vlSelf->soc__DOT__u_uart__DOT__lcr = 0U;
    }
    if ((((IData)(vlSelf->soc__DOT__mem_req) & (IData)(vlSelf->soc__DOT__mem_we)) 
         & (0x40U == (vlSelf->soc__DOT__mem_addr >> 0x19U)))) {
        if ((1U & (IData)(vlSelf->soc__DOT__mem_wstrb))) {
            __Vdlyvval__soc__DOT__ram__v0 = (0xffU 
                                             & vlSelf->soc__DOT__mem_wdata);
            __Vdlyvset__soc__DOT__ram__v0 = 1U;
            __Vdlyvlsb__soc__DOT__ram__v0 = 0U;
            __Vdlyvdim0__soc__DOT__ram__v0 = (0x7fffffU 
                                              & (vlSelf->soc__DOT__mem_addr 
                                                 >> 2U));
        }
        if ((2U & (IData)(vlSelf->soc__DOT__mem_wstrb))) {
            __Vdlyvval__soc__DOT__ram__v1 = (0xffU 
                                             & (vlSelf->soc__DOT__mem_wdata 
                                                >> 8U));
            __Vdlyvset__soc__DOT__ram__v1 = 1U;
            __Vdlyvlsb__soc__DOT__ram__v1 = 8U;
            __Vdlyvdim0__soc__DOT__ram__v1 = (0x7fffffU 
                                              & (vlSelf->soc__DOT__mem_addr 
                                                 >> 2U));
        }
        if ((4U & (IData)(vlSelf->soc__DOT__mem_wstrb))) {
            __Vdlyvval__soc__DOT__ram__v2 = (0xffU 
                                             & (vlSelf->soc__DOT__mem_wdata 
                                                >> 0x10U));
            __Vdlyvset__soc__DOT__ram__v2 = 1U;
            __Vdlyvlsb__soc__DOT__ram__v2 = 0x10U;
            __Vdlyvdim0__soc__DOT__ram__v2 = (0x7fffffU 
                                              & (vlSelf->soc__DOT__mem_addr 
                                                 >> 2U));
        }
        if ((8U & (IData)(vlSelf->soc__DOT__mem_wstrb))) {
            __Vdlyvval__soc__DOT__ram__v3 = (vlSelf->soc__DOT__mem_wdata 
                                             >> 0x18U);
            __Vdlyvset__soc__DOT__ram__v3 = 1U;
            __Vdlyvlsb__soc__DOT__ram__v3 = 0x18U;
            __Vdlyvdim0__soc__DOT__ram__v3 = (0x7fffffU 
                                              & (vlSelf->soc__DOT__mem_addr 
                                                 >> 2U));
        }
    }
    if (((IData)(vlSelf->dbg_we) & (0x40U == (vlSelf->dbg_addr 
                                              >> 0x19U)))) {
        __Vdlyvval__soc__DOT__ram__v4 = vlSelf->dbg_wdata;
        __Vdlyvset__soc__DOT__ram__v4 = 1U;
        __Vdlyvdim0__soc__DOT__ram__v4 = (0x7fffffU 
                                          & (vlSelf->dbg_addr 
                                             >> 2U));
    }
    vlSelf->soc__DOT__u_uart__DOT__tx_tail = __Vdly__soc__DOT__u_uart__DOT__tx_tail;
    vlSelf->soc__DOT__u_uart__DOT__rx_tail = __Vdly__soc__DOT__u_uart__DOT__rx_tail;
    vlSelf->soc__DOT__u_uart__DOT__tx_head = __Vdly__soc__DOT__u_uart__DOT__tx_head;
    if (__Vdlyvset__soc__DOT__u_uart__DOT__txf__v0) {
        vlSelf->soc__DOT__u_uart__DOT__txf[__Vdlyvdim0__soc__DOT__u_uart__DOT__txf__v0] 
            = __Vdlyvval__soc__DOT__u_uart__DOT__txf__v0;
    }
    vlSelf->soc__DOT__u_clint__DOT__tick_div = __Vdly__soc__DOT__u_clint__DOT__tick_div;
    vlSelf->soc__DOT__u_uart__DOT__rx_head = __Vdly__soc__DOT__u_uart__DOT__rx_head;
    if (__Vdlyvset__soc__DOT__u_uart__DOT__rxf__v0) {
        vlSelf->soc__DOT__u_uart__DOT__rxf[__Vdlyvdim0__soc__DOT__u_uart__DOT__rxf__v0] 
            = __Vdlyvval__soc__DOT__u_uart__DOT__rxf__v0;
    }
    if (__Vdlyvset__soc__DOT__u_uart__DOT__rxf__v1) {
        vlSelf->soc__DOT__u_uart__DOT__rxf[__Vdlyvdim0__soc__DOT__u_uart__DOT__rxf__v1] 
            = __Vdlyvval__soc__DOT__u_uart__DOT__rxf__v1;
    }
    if (__Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v0) {
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[__Vdlyvdim0__soc__DOT__u_plic__DOT__priority_reg__v0] 
            = __Vdlyvval__soc__DOT__u_plic__DOT__priority_reg__v0;
    }
    if (__Vdlyvset__soc__DOT__u_plic__DOT__priority_reg__v1) {
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[1U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[2U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[3U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[4U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[5U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[6U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[7U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[8U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[9U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0xaU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0xbU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0xcU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0xdU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0xeU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0xfU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x10U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x11U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x12U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x13U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x14U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x15U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x16U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x17U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x18U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x19U] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x1aU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x1bU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x1cU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x1dU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x1eU] = 0U;
        vlSelf->soc__DOT__u_plic__DOT__priority_reg[0x1fU] = 0U;
    }
    if (__Vdlyvset__soc__DOT__ram__v0) {
        vlSelf->soc__DOT__ram[__Vdlyvdim0__soc__DOT__ram__v0] 
            = (((~ ((IData)(0xffU) << (IData)(__Vdlyvlsb__soc__DOT__ram__v0))) 
                & vlSelf->soc__DOT__ram[__Vdlyvdim0__soc__DOT__ram__v0]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__soc__DOT__ram__v0) 
                                   << (IData)(__Vdlyvlsb__soc__DOT__ram__v0))));
    }
    if (__Vdlyvset__soc__DOT__ram__v1) {
        vlSelf->soc__DOT__ram[__Vdlyvdim0__soc__DOT__ram__v1] 
            = (((~ ((IData)(0xffU) << (IData)(__Vdlyvlsb__soc__DOT__ram__v1))) 
                & vlSelf->soc__DOT__ram[__Vdlyvdim0__soc__DOT__ram__v1]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__soc__DOT__ram__v1) 
                                   << (IData)(__Vdlyvlsb__soc__DOT__ram__v1))));
    }
    if (__Vdlyvset__soc__DOT__ram__v2) {
        vlSelf->soc__DOT__ram[__Vdlyvdim0__soc__DOT__ram__v2] 
            = (((~ ((IData)(0xffU) << (IData)(__Vdlyvlsb__soc__DOT__ram__v2))) 
                & vlSelf->soc__DOT__ram[__Vdlyvdim0__soc__DOT__ram__v2]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__soc__DOT__ram__v2) 
                                   << (IData)(__Vdlyvlsb__soc__DOT__ram__v2))));
    }
    if (__Vdlyvset__soc__DOT__ram__v3) {
        vlSelf->soc__DOT__ram[__Vdlyvdim0__soc__DOT__ram__v3] 
            = (((~ ((IData)(0xffU) << (IData)(__Vdlyvlsb__soc__DOT__ram__v3))) 
                & vlSelf->soc__DOT__ram[__Vdlyvdim0__soc__DOT__ram__v3]) 
               | (0xffffffffULL & ((IData)(__Vdlyvval__soc__DOT__ram__v3) 
                                   << (IData)(__Vdlyvlsb__soc__DOT__ram__v3))));
    }
    if (__Vdlyvset__soc__DOT__ram__v4) {
        vlSelf->soc__DOT__ram[__Vdlyvdim0__soc__DOT__ram__v4] 
            = __Vdlyvval__soc__DOT__ram__v4;
    }
    vlSelf->soc__DOT__u_cpu__DOT__lr_valid = __Vdly__soc__DOT__u_cpu__DOT__lr_valid;
    vlSelf->soc__DOT__u_cpu__DOT__lr_addr = __Vdly__soc__DOT__u_cpu__DOT__lr_addr;
    vlSelf->soc__DOT__u_cpu__DOT__instret_cnt = __Vdly__soc__DOT__u_cpu__DOT__instret_cnt;
    vlSelf->soc__DOT__u_cpu__DOT__mepc = __Vdly__soc__DOT__u_cpu__DOT__mepc;
    vlSelf->soc__DOT__u_cpu__DOT__mtvec = __Vdly__soc__DOT__u_cpu__DOT__mtvec;
    vlSelf->soc__DOT__u_cpu__DOT__priv_mode = __Vdly__soc__DOT__u_cpu__DOT__priv_mode;
    vlSelf->soc__DOT__u_cpu__DOT__pc = __Vdly__soc__DOT__u_cpu__DOT__pc;
    if (__Vdlyvset__soc__DOT__u_cpu__DOT__x__v0) {
        vlSelf->soc__DOT__u_cpu__DOT__x[__Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v0] 
            = __Vdlyvval__soc__DOT__u_cpu__DOT__x__v0;
    }
    if (__Vdlyvset__soc__DOT__u_cpu__DOT__x__v1) {
        vlSelf->soc__DOT__u_cpu__DOT__x[__Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v1] 
            = __Vdlyvval__soc__DOT__u_cpu__DOT__x__v1;
    }
    if (__Vdlyvset__soc__DOT__u_cpu__DOT__x__v2) {
        vlSelf->soc__DOT__u_cpu__DOT__x[__Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v2] 
            = __Vdlyvval__soc__DOT__u_cpu__DOT__x__v2;
    }
    if (__Vdlyvset__soc__DOT__u_cpu__DOT__x__v3) {
        vlSelf->soc__DOT__u_cpu__DOT__x[__Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v3] 
            = __Vdlyvval__soc__DOT__u_cpu__DOT__x__v3;
    }
    if (__Vdlyvset__soc__DOT__u_cpu__DOT__x__v4) {
        vlSelf->soc__DOT__u_cpu__DOT__x[__Vdlyvdim0__soc__DOT__u_cpu__DOT__x__v4] 
            = __Vdlyvval__soc__DOT__u_cpu__DOT__x__v4;
    }
    if (__Vdlyvset__soc__DOT__u_cpu__DOT__x__v5) {
        vlSelf->soc__DOT__u_cpu__DOT__x[0U] = 0U;
    }
    if (__Vdlyvset__soc__DOT__u_cpu__DOT__x__v6) {
        vlSelf->soc__DOT__u_cpu__DOT__x[1U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[2U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[3U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[4U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[5U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[6U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[7U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[8U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[9U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0xaU] = __Vdlyvval__soc__DOT__u_cpu__DOT__x__v15;
        vlSelf->soc__DOT__u_cpu__DOT__x[0xbU] = __Vdlyvval__soc__DOT__u_cpu__DOT__x__v16;
        vlSelf->soc__DOT__u_cpu__DOT__x[0xcU] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0xdU] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0xeU] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0xfU] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x10U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x11U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x12U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x13U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x14U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x15U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x16U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x17U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x18U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x19U] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x1aU] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x1bU] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x1cU] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x1dU] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x1eU] = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__x[0x1fU] = 0U;
    }
    vlSelf->soc__DOT__u_cpu__DOT__state = __Vdly__soc__DOT__u_cpu__DOT__state;
    vlSelf->tx_byte_out = vlSelf->soc__DOT__u_uart__DOT__txf
        [vlSelf->soc__DOT__u_uart__DOT__tx_tail];
    vlSelf->tx_stb_out = (0U != (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count));
    vlSelf->rx_full = (0x10U == (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count));
    vlSelf->soc__DOT__u_uart__DOT__rx_push_ext = ((IData)(vlSelf->rx_stb_in) 
                                                  & (0x10U 
                                                     != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count)));
    vlSelf->dbg_rdata = vlSelf->soc__DOT__ram[(0x7fffffU 
                                               & (vlSelf->dbg_addr 
                                                  >> 2U))];
    vlSelf->sim_finish = vlSelf->soc__DOT__sim_finish_reg;
    soc__DOT__u_uart__DOT__iir_cause = (((0U != (IData)(vlSelf->soc__DOT__u_uart__DOT__rx_count)) 
                                         & (IData)(vlSelf->soc__DOT__u_uart__DOT__ier))
                                         ? 2U : (((0U 
                                                   == (IData)(vlSelf->soc__DOT__u_uart__DOT__tx_count)) 
                                                  & ((IData)(vlSelf->soc__DOT__u_uart__DOT__ier) 
                                                     >> 1U))
                                                  ? 1U
                                                  : 0U));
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
    soc__DOT__u_cpu__DOT__ld_comb = (((QData)((IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_data2)) 
                                      << 0x20U) | (QData)((IData)(vlSelf->soc__DOT__u_cpu__DOT__ld_data1)));
    vlSelf->soc__DOT__u_cpu__DOT__mstatus_MIE = (1U 
                                                 & (vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                                                    >> 3U));
    vlSelf->soc__DOT__u_cpu__DOT__mstatus_MPP = (3U 
                                                 & (vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                                                    >> 0xbU));
    vlSelf->soc__DOT__u_cpu__DOT__mstatus_MPIE = (1U 
                                                  & (vlSelf->soc__DOT__u_cpu__DOT__mstatus 
                                                     >> 7U));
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
    vlSelf->soc__DOT__mem_we = ((6U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                | ((7U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                   | (9U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))));
    vlSelf->soc__DOT__u_cpu__DOT__csr_addr = (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                              >> 0x14U);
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
    soc__DOT__u_cpu__DOT____VdfgTmp_hb2337b87__0 = 
        vlSelf->soc__DOT__u_cpu__DOT__x[(0x1fU & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0x14U))];
    soc__DOT__u_cpu__DOT____VdfgTmp_hbd8214b6__0 = 
        vlSelf->soc__DOT__u_cpu__DOT__x[(0x1fU & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0xfU))];
    soc__DOT__u_cpu__DOT__mip_val = (((IData)((0U != vlSelf->soc__DOT__u_plic__DOT__fire)) 
                                      << 0xbU) | ((
                                                   (vlSelf->soc__DOT__u_clint__DOT__mtime_cnt 
                                                    >= vlSelf->soc__DOT__u_clint__DOT__mtimecmp) 
                                                   << 7U) 
                                                  | (8U 
                                                     & (vlSelf->soc__DOT__u_clint__DOT__msip_reg 
                                                        << 3U))));
    vlSelf->soc__DOT__mem_wstrb = ((6U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                    ? (IData)(vlSelf->soc__DOT__u_cpu__DOT__st_wstrb1)
                                    : ((7U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                        ? (IData)(vlSelf->soc__DOT__u_cpu__DOT__st_wstrb2)
                                        : 0xfU));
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
    vlSelf->soc__DOT__mem_req = ((1U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                 | ((3U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                    | ((4U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state)) 
                                       | (IData)(vlSelf->soc__DOT__mem_we))));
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
    if ((0U == (0x1fU & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                         >> 0x14U)))) {
        soc__DOT__u_cpu__DOT____VdfgTmp_h78d5e9a9__0 = 0U;
        vlSelf->soc__DOT__u_cpu__DOT__rs2_val = 0U;
    } else {
        soc__DOT__u_cpu__DOT____VdfgTmp_h78d5e9a9__0 
            = (0x1fU & soc__DOT__u_cpu__DOT____VdfgTmp_hb2337b87__0);
        vlSelf->soc__DOT__u_cpu__DOT__rs2_val = soc__DOT__u_cpu__DOT____VdfgTmp_hb2337b87__0;
    }
    vlSelf->soc__DOT__u_cpu__DOT__rs1_val = ((0U == 
                                              (0x1fU 
                                               & (vlSelf->soc__DOT__u_cpu__DOT__instr 
                                                  >> 0xfU)))
                                              ? 0U : soc__DOT__u_cpu__DOT____VdfgTmp_hbd8214b6__0);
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
    vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_u = ((IData)(soc__DOT__u_cpu__DOT__is_ecall) 
                                                 & (0U 
                                                    == (IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode)));
    vlSelf->soc__DOT__u_cpu__DOT__exc_ecall_m = ((IData)(soc__DOT__u_cpu__DOT__is_ecall) 
                                                 & (3U 
                                                    == (IData)(vlSelf->soc__DOT__u_cpu__DOT__priv_mode)));
    vlSelf->soc__DOT__mem_wdata = ((9U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                    ? ((3U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__amo_funct5))
                                        ? vlSelf->soc__DOT__u_cpu__DOT__amo_rs2
                                        : soc__DOT__u_cpu__DOT__amo_calc)
                                    : ((6U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                        ? vlSelf->soc__DOT__u_cpu__DOT__st_wdata1
                                        : ((7U == (IData)(vlSelf->soc__DOT__u_cpu__DOT__state))
                                            ? vlSelf->soc__DOT__u_cpu__DOT__st_wdata2
                                            : vlSelf->soc__DOT__u_cpu__DOT__rs2_val)));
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
    soc__DOT__u_uart__DOT____VdfgTmp_hed8d8bb2__0 = 
        ((~ (vlSelf->soc__DOT__mem_addr >> 2U)) & (IData)(vlSelf->soc__DOT__u_uart__DOT__bus_wr));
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

void Vsoc___024root___eval_nba(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_nba\n"); );
    // Body
    if ((1ULL & vlSelf->__VnbaTriggered.word(0U))) {
        Vsoc___024root___nba_sequent__TOP__0(vlSelf);
    }
}

void Vsoc___024root___eval_triggers__act(Vsoc___024root* vlSelf);

bool Vsoc___024root___eval_phase__act(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_phase__act\n"); );
    // Init
    VlTriggerVec<1> __VpreTriggered;
    CData/*0:0*/ __VactExecute;
    // Body
    Vsoc___024root___eval_triggers__act(vlSelf);
    __VactExecute = vlSelf->__VactTriggered.any();
    if (__VactExecute) {
        __VpreTriggered.andNot(vlSelf->__VactTriggered, vlSelf->__VnbaTriggered);
        vlSelf->__VnbaTriggered.thisOr(vlSelf->__VactTriggered);
        Vsoc___024root___eval_act(vlSelf);
    }
    return (__VactExecute);
}

bool Vsoc___024root___eval_phase__nba(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_phase__nba\n"); );
    // Init
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = vlSelf->__VnbaTriggered.any();
    if (__VnbaExecute) {
        Vsoc___024root___eval_nba(vlSelf);
        vlSelf->__VnbaTriggered.clear();
    }
    return (__VnbaExecute);
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vsoc___024root___dump_triggers__ico(Vsoc___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vsoc___024root___dump_triggers__nba(Vsoc___024root* vlSelf);
#endif  // VL_DEBUG
#ifdef VL_DEBUG
VL_ATTR_COLD void Vsoc___024root___dump_triggers__act(Vsoc___024root* vlSelf);
#endif  // VL_DEBUG

void Vsoc___024root___eval(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval\n"); );
    // Init
    IData/*31:0*/ __VicoIterCount;
    CData/*0:0*/ __VicoContinue;
    IData/*31:0*/ __VnbaIterCount;
    CData/*0:0*/ __VnbaContinue;
    // Body
    __VicoIterCount = 0U;
    vlSelf->__VicoFirstIteration = 1U;
    __VicoContinue = 1U;
    while (__VicoContinue) {
        if (VL_UNLIKELY((0x64U < __VicoIterCount))) {
#ifdef VL_DEBUG
            Vsoc___024root___dump_triggers__ico(vlSelf);
#endif
            VL_FATAL_MT("rtl/soc.v", 23, "", "Input combinational region did not converge.");
        }
        __VicoIterCount = ((IData)(1U) + __VicoIterCount);
        __VicoContinue = 0U;
        if (Vsoc___024root___eval_phase__ico(vlSelf)) {
            __VicoContinue = 1U;
        }
        vlSelf->__VicoFirstIteration = 0U;
    }
    __VnbaIterCount = 0U;
    __VnbaContinue = 1U;
    while (__VnbaContinue) {
        if (VL_UNLIKELY((0x64U < __VnbaIterCount))) {
#ifdef VL_DEBUG
            Vsoc___024root___dump_triggers__nba(vlSelf);
#endif
            VL_FATAL_MT("rtl/soc.v", 23, "", "NBA region did not converge.");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        __VnbaContinue = 0U;
        vlSelf->__VactIterCount = 0U;
        vlSelf->__VactContinue = 1U;
        while (vlSelf->__VactContinue) {
            if (VL_UNLIKELY((0x64U < vlSelf->__VactIterCount))) {
#ifdef VL_DEBUG
                Vsoc___024root___dump_triggers__act(vlSelf);
#endif
                VL_FATAL_MT("rtl/soc.v", 23, "", "Active region did not converge.");
            }
            vlSelf->__VactIterCount = ((IData)(1U) 
                                       + vlSelf->__VactIterCount);
            vlSelf->__VactContinue = 0U;
            if (Vsoc___024root___eval_phase__act(vlSelf)) {
                vlSelf->__VactContinue = 1U;
            }
        }
        if (Vsoc___024root___eval_phase__nba(vlSelf)) {
            __VnbaContinue = 1U;
        }
    }
}

#ifdef VL_DEBUG
void Vsoc___024root___eval_debug_assertions(Vsoc___024root* vlSelf) {
    if (false && vlSelf) {}  // Prevent unused
    Vsoc__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vsoc___024root___eval_debug_assertions\n"); );
    // Body
    if (VL_UNLIKELY((vlSelf->clk & 0xfeU))) {
        Verilated::overWidthError("clk");}
    if (VL_UNLIKELY((vlSelf->rst_n & 0xfeU))) {
        Verilated::overWidthError("rst_n");}
    if (VL_UNLIKELY((vlSelf->dbg_we & 0xfeU))) {
        Verilated::overWidthError("dbg_we");}
    if (VL_UNLIKELY((vlSelf->rx_stb_in & 0xfeU))) {
        Verilated::overWidthError("rx_stb_in");}
}
#endif  // VL_DEBUG
