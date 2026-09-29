// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtemplate_tb.h for the primary calling header

#include "Vtemplate_tb__pch.h"

VlCoroutine Vtemplate_tb___024root___eval_initial__TOP__Vtiming__0(Vtemplate_tb___024root* vlSelf);
VlCoroutine Vtemplate_tb___024root___eval_initial__TOP__Vtiming__1(Vtemplate_tb___024root* vlSelf);

void Vtemplate_tb___024root___eval_initial(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_initial\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_initial__TOP
        vlSymsp->_vm_contextp__->dumpfile("template_tb.vcd"s);
        vlSymsp->_traceDumpOpen();
        (void)VL_SYSTEM_II(0x64617465U);
    }
    Vtemplate_tb___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtemplate_tb___024root___eval_initial__TOP__Vtiming__1(vlSelf);
}

VlCoroutine Vtemplate_tb___024root___eval_initial__TOP__Vtiming__0(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.template_tb__DOT__clk = 0U;
    while (true) {
        co_await vlSelfRef.__VdlySched.delay(0x0000000000001388ULL, 
                                             nullptr, 
                                             "/eecs/home/uw0417/eecs4201_dblVision/verif/template_tb.sv", 
                                             47);
        vlSelfRef.template_tb__DOT__clk = (1U & (~ (IData)(vlSelfRef.template_tb__DOT__clk)));
    }
    co_return;
}

VlCoroutine Vtemplate_tb___024root___eval_initial__TOP__Vtiming__1(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "/eecs/home/uw0417/eecs4201_dblVision/verif/template_tb.sv", 
                                             18);
        vlSelfRef.template_tb__DOT__clk = (1U & (~ (IData)(vlSelfRef.template_tb__DOT__clk)));
    }
    co_return;
}

bool Vtemplate_tb___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___trigger_anySet__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        if (in[n]) {
            return (1U);
        }
        n = ((IData)(1U) + n);
    } while ((1U > n));
    return (0U);
}

void Vtemplate_tb___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___trigger_orInto__act_vec_vec\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = (out[n] | in[n]);
        n = ((IData)(1U) + n);
    } while ((0U >= n));
}

#ifdef VL_DEBUG
VL_ATTR_COLD void Vtemplate_tb___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtemplate_tb___024root___eval_phase__act(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_phase__act\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        ((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                          << 1U) 
                                                         | ((IData)(vlSelfRef.template_tb__DOT__clk) 
                                                            & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__template_tb__DOT__clk__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__template_tb__DOT__clk__0 
            = vlSelfRef.template_tb__DOT__clk;
    }
    Vtemplate_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtemplate_tb___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtemplate_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtemplate_tb___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        {
            // Inlined CFunc: _timing_resume
            if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
                vlSelfRef.__VdlySched.resume();
            }
        }
    }
    return (__VactExecute);
}

bool Vtemplate_tb___024root___eval_phase__inact(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_phase__inact\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/template_tb.sv", 14, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtemplate_tb___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

bool Vtemplate_tb___024root___eval_phase__nba(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_phase__nba\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtemplate_tb___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_nba
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__0
                    IData/*31:0*/ __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__test_counter;
                    __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__test_counter = 0;
                    IData/*31:0*/ __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__counter;
                    __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__counter = 0;
                    __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__counter 
                        = vlSelfRef.template_tb__DOT__counter;
                    __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__test_counter 
                        = vlSelfRef.template_tb__DOT__test_counter;
                    if (vlSelfRef.template_tb__DOT__rst) {
                        vlSelfRef.template_tb__DOT__alusel = 0U;
                        vlSelfRef.template_tb__DOT__rs1 = 0U;
                        vlSelfRef.template_tb__DOT__rs2 = 0U;
                        __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__test_counter = 0U;
                    } else if (VL_LIKELY((VL_GTS_III(32, 0x0000000aU, vlSelfRef.template_tb__DOT__test_counter)))) {
                        __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__test_counter 
                            = ((IData)(1U) + vlSelfRef.template_tb__DOT__test_counter);
                        vlSelfRef.template_tb__DOT____VlemExpr_0 
                            = VL_URANDOM_RANGE_I(9U, 0U);
                        vlSelfRef.template_tb__DOT__alusel 
                            = (0x0000000fU & vlSelfRef.template_tb__DOT____VlemExpr_0);
                        vlSelfRef.template_tb__DOT__rs1 
                            = VL_RANDOM_I();
                        vlSelfRef.template_tb__DOT__rs2 
                            = VL_RANDOM_I();
                    } else {
                        VL_WRITEF_NX("=========================================\nCompleted 10 Tests. Simulation Complete!\n=========================================\n",0);
                        VL_FINISH_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/template_tb.sv", 88, "");
                    }
                    vlSelfRef.template_tb__DOT__test_counter 
                        = __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__test_counter;
                    __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__counter 
                        = ((IData)(1U) + vlSelfRef.template_tb__DOT__counter);
                    vlSelfRef.template_tb__DOT__rst 
                        = VL_GTS_III(32, 2U, vlSelfRef.template_tb__DOT__counter);
                    if (VL_UNLIKELY(((0x00000032U <= vlSelfRef.template_tb__DOT__counter)))) {
                        VL_WRITEF_NX("========== Simulation TIMEOUT!!! ==========\n",0);
                        VL_FINISH_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/template_tb.sv", 107, "");
                    }
                    vlSelfRef.template_tb__DOT__counter 
                        = __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__0___Vdly__template_tb__DOT__counter;
                }
                vlSelfRef.__Vm_traceActivity[1U] = 1U;
            }
        }
        Vtemplate_tb___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

void Vtemplate_tb___024root___eval(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vtemplate_tb___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/template_tb.sv", 14, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VinactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VinactIterCount)))) {
                VL_FATAL_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/template_tb.sv", 14, "", "DIDNOTCONVERGE: Inactive region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VinactIterCount = ((IData)(1U) 
                                           + vlSelfRef.__VinactIterCount);
            vlSelfRef.__VactIterCount = 0U;
            do {
                if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                    Vtemplate_tb___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
                    VL_FATAL_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/template_tb.sv", 14, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
                }
                vlSelfRef.__VactIterCount = ((IData)(1U) 
                                             + vlSelfRef.__VactIterCount);
                vlSelfRef.__VactPhaseResult = Vtemplate_tb___024root___eval_phase__act(vlSelf);
            } while (vlSelfRef.__VactPhaseResult);
            vlSelfRef.__VinactPhaseResult = Vtemplate_tb___024root___eval_phase__inact(vlSelf);
        } while (vlSelfRef.__VinactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vtemplate_tb___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

#ifdef VL_DEBUG
void Vtemplate_tb___024root___eval_debug_assertions(Vtemplate_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root___eval_debug_assertions\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
