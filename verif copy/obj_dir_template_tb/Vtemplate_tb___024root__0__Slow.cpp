// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtemplate_tb.h for the primary calling header

#include "Vtemplate_tb__pch.h"

VL_ATTR_COLD void Vtemplate_tb___024root___eval_static(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_static\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_static__TOP
        vlSelfRef.template_tb__DOT__clk = 0U;
        vlSelfRef.template_tb__DOT__rst = 1U;
        vlSelfRef.template_tb__DOT__test_counter = 0U;
        vlSelfRef.template_tb__DOT__counter = 0U;
    }
    {
        // Inlined CFunc: __Vm_traceActivitySetAll
        vlSelfRef.__Vm_traceActivity[0U] = 1U;
        vlSelfRef.__Vm_traceActivity[1U] = 1U;
    }
    vlSelfRef.__Vtrigprevexpr___TOP__template_tb__DOT__clk__0 = 0U;
    do {
        vlSelfRef.__VactTriggeredAcc[vlSelfRef.__Vi] 
            = vlSelfRef.__VactTriggered[vlSelfRef.__Vi];
        vlSelfRef.__Vi = ((IData)(1U) + vlSelfRef.__Vi);
    } while ((0U >= vlSelfRef.__Vi));
}

VL_ATTR_COLD void Vtemplate_tb___024root___eval_final(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_final\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

VL_ATTR_COLD void Vtemplate_tb___024root___eval_settle(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_settle\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}

bool Vtemplate_tb___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in);

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtemplate_tb___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___dump_triggers__act\n"); );
    // Body
    if ((1U & (~ (IData)(Vtemplate_tb___024root___trigger_anySet__act(triggers))))) {
        VL_DBG_MSGS("         No '" + tag + "' region triggers active\n");
    }
    if ((1U & (IData)(triggers[0U]))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 0 is active: @(posedge template_tb.clk)\n");
    }
    if ((1U & (IData)((triggers[0U] >> 1U)))) {
        VL_DBG_MSGS("         '" + tag + "' region trigger index 1 is active: @([true] __VdlySched.awaitingCurrentTime())\n");
    }
}
#endif  // VL_DEBUG

VL_ATTR_COLD void Vtemplate_tb___024root___ctor_var_reset(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___ctor_var_reset\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    const uint64_t __VscopeHash = VL_MURMUR64_HASH(vlSelf->vlNamep);
    vlSelf->template_tb__DOT__rs1 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 10992358528167184522ull);
    vlSelf->template_tb__DOT__rs2 = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 9915160901456739634ull);
    vlSelf->template_tb__DOT__alusel = VL_SCOPED_RAND_RESET_I(4, __VscopeHash, 9184274712236235009ull);
    vlSelf->template_tb__DOT__hut__DOT__pc_i = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 14279552803451289499ull);
    vlSelf->template_tb__DOT__hut__DOT__funct3_i = VL_SCOPED_RAND_RESET_I(3, __VscopeHash, 2638102639720475765ull);
    vlSelf->template_tb__DOT__hut__DOT__funct7_i = VL_SCOPED_RAND_RESET_I(7, __VscopeHash, 2539227129437255461ull);
    vlSelf->template_tb__DOT__hut__DOT__imm_i = VL_SCOPED_RAND_RESET_I(32, __VscopeHash, 4595006152254609559ull);
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggered[__Vi0] = 0;
    }
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VactTriggeredAcc[__Vi0] = 0;
    }
    vlSelf->__Vtrigprevexpr___TOP__template_tb__DOT__clk__0 = 0;
    for (int __Vi0 = 0; __Vi0 < 1; ++__Vi0) {
        vlSelf->__VnbaTriggered[__Vi0] = 0;
    }
    vlSelf->__Vi = 0;
    for (int __Vi0 = 0; __Vi0 < 2; ++__Vi0) {
        vlSelf->__Vm_traceActivity[__Vi0] = 0;
    }
}
