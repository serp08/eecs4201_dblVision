// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Tracing implementation internals

#include "verilated_vcd_c.h"
#include "Vtemplate_tb__Syms.h"


void Vtemplate_tb___024root__trace_chg_0_sub_0(Vtemplate_tb___024root* vlSelf, VerilatedVcd::Buffer* bufp);

void Vtemplate_tb___024root__trace_chg_0(void* voidSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root__trace_chg_0\n"); );
    // Body
    Vtemplate_tb___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtemplate_tb___024root*>(voidSelf);
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (VL_UNLIKELY(!vlSymsp->__Vm_activity)) return;
    Vtemplate_tb___024root__trace_chg_0_sub_0((&vlSymsp->TOP), bufp);
}

void Vtemplate_tb___024root__trace_chg_0_sub_0(Vtemplate_tb___024root* vlSelf, VerilatedVcd::Buffer* bufp) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root__trace_chg_0_sub_0\n"); );
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    uint32_t* const oldp VL_ATTR_UNUSED = bufp->oldp(vlSymsp->__Vm_baseCode + 0);
    if (VL_UNLIKELY((vlSelfRef.__Vm_traceActivity[1U]))) {
        bufp->chgBit(oldp+0,(vlSelfRef.template_tb__DOT__rst));
        bufp->chgIData(oldp+1,(vlSelfRef.template_tb__DOT__rs1),32);
        bufp->chgIData(oldp+2,(vlSelfRef.template_tb__DOT__rs2),32);
        bufp->chgIData(oldp+3,(((8U & (IData)(vlSelfRef.template_tb__DOT__alusel))
                                 ? (1U & (- (IData)((IData)(
                                                            ((0U 
                                                              == 
                                                              (6U 
                                                               & (IData)(vlSelfRef.template_tb__DOT__alusel))) 
                                                             & (vlSelfRef.template_tb__DOT__rs1 
                                                                < vlSelfRef.template_tb__DOT__rs2))))))
                                 : ((4U & (IData)(vlSelfRef.template_tb__DOT__alusel))
                                     ? ((2U & (IData)(vlSelfRef.template_tb__DOT__alusel))
                                         ? VL_SHIFTR_III(32,32,32, vlSelfRef.template_tb__DOT__rs1, vlSelfRef.template_tb__DOT__rs2)
                                         : ((1U & (IData)(vlSelfRef.template_tb__DOT__alusel))
                                             ? VL_SHIFTL_III(32,32,32, vlSelfRef.template_tb__DOT__rs1, vlSelfRef.template_tb__DOT__rs2)
                                             : (vlSelfRef.template_tb__DOT__rs1 
                                                ^ vlSelfRef.template_tb__DOT__rs2)))
                                     : ((2U & (IData)(vlSelfRef.template_tb__DOT__alusel))
                                         ? ((1U & (IData)(vlSelfRef.template_tb__DOT__alusel))
                                             ? (vlSelfRef.template_tb__DOT__rs1 
                                                | vlSelfRef.template_tb__DOT__rs2)
                                             : (vlSelfRef.template_tb__DOT__rs1 
                                                & vlSelfRef.template_tb__DOT__rs2))
                                         : ((1U & (IData)(vlSelfRef.template_tb__DOT__alusel))
                                             ? (vlSelfRef.template_tb__DOT__rs1 
                                                - vlSelfRef.template_tb__DOT__rs2)
                                             : (vlSelfRef.template_tb__DOT__rs1 
                                                + vlSelfRef.template_tb__DOT__rs2)))))),32);
        bufp->chgCData(oldp+4,(vlSelfRef.template_tb__DOT__alusel),4);
        bufp->chgIData(oldp+5,(vlSelfRef.template_tb__DOT__test_counter),32);
        bufp->chgIData(oldp+6,(vlSelfRef.template_tb__DOT__counter),32);
    }
    bufp->chgBit(oldp+7,(vlSelfRef.template_tb__DOT__clk));
}

void Vtemplate_tb___024root__trace_cleanup(void* voidSelf, VerilatedVcd* /*unused*/) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtemplate_tb___024root__trace_cleanup\n"); );
    // Body
    Vtemplate_tb___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtemplate_tb___024root*>(voidSelf);
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    vlSymsp->__Vm_activity = false;
    vlSymsp->TOP.__Vm_traceActivity[0U] = 0U;
    vlSymsp->TOP.__Vm_traceActivity[1U] = 0U;
}
