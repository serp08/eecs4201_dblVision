// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Design implementation internals
// See Vtop_tb.h for the primary calling header

#include "Vtop_tb__pch.h"

VlCoroutine Vtop_tb___024root___eval_initial__TOP__Vtiming__0(Vtop_tb___024root* vlSelf);
VlCoroutine Vtop_tb___024root___eval_initial__TOP__Vtiming__1(Vtop_tb___024root* vlSelf);

void Vtop_tb___024root___eval_initial(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___eval_initial\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    {
        // Inlined CFunc: _eval_initial__TOP
        IData/*31:0*/ __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT____VlemExpr_0;
        IData/*31:0*/ __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i;
        __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i = 0;
        __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT____VlemExpr_0 
            = VL_VALUEPLUSARGS_INN(64, "MEM_PATH=%s"s, 
                                   vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__mem_path);
        if (VL_LIKELY((__Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT____VlemExpr_0))) {
            VL_READMEM_N(true, 32, 1000, 0, vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__mem_path
                         ,  &(vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__temp_memory)
                         , 0, ~0ULL);
        } else {
            VL_WRITEF_NX("[%0t] %%Fatal: main_memory.sv:63: Assertion failed in %m: MEM_PATH not provided\n",3, 'M',vlSymsp->name(),"top_tb.hut.memory1.ram.unnamedblk1", 'T',-9
                         , '#',64,VL_TIME_UNITED_Q(1000));
            VL_STOP_MT("/eecs/home/uw0417/eecs4201_dblVision/code/main_memory.sv", 63, "", false);
        }
        __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i = 0U;
        while (VL_GTS_III(32, 0x00040000U, __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i)) {
            vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory[(0x0003ffffU 
                                                                                & __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i)] 
                = (VL_GTS_III(32, 0x000003e8U, __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i)
                    ? ((0x03e7U >= (0x000003ffU & __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i))
                        ? vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__temp_memory
                       [(0x000003ffU & __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i)]
                        : 0U) : 0U);
            __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i 
                = ((IData)(1U) + __Vinline_0__eval_initial__TOP_top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__unnamedblk1__DOT__unnamedblk2__DOT__i);
        }
        VL_WRITEF_NX("MEMORY: Loaded program\n",0);
    }
    Vtop_tb___024root___eval_initial__TOP__Vtiming__0(vlSelf);
    Vtop_tb___024root___eval_initial__TOP__Vtiming__1(vlSelf);
}

void Vtop_tb___024root____VbeforeTrig_hdef923d0__0(Vtop_tb___024root* vlSelf, const char* __VeventDescription);
void Vtop_tb___024root____VbeforeTrig_h9a734506__0(Vtop_tb___024root* vlSelf, const char* __VeventDescription);

VlCoroutine Vtop_tb___024root___eval_initial__TOP__Vtiming__0(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___eval_initial__TOP__Vtiming__0\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSymsp->_vm_contextp__->dumpfile("top_tb.vcd"s);
    vlSymsp->_traceDumpOpen();
    (void)VL_SYSTEM_II(0x64617465U);
    while (vlSelfRef.top_tb__DOT__rst) {
        Vtop_tb___024root____VbeforeTrig_hdef923d0__0(vlSelf, 
                                                      "@( (~ top_tb.rst))");
        co_await vlSelfRef.__VtrigSched_hdef923d0__0.trigger(1U, 
                                                             nullptr, 
                                                             "@( (~ top_tb.rst))", 
                                                             "/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 
                                                             123);
    }
    while (true) {
        Vtop_tb___024root____VbeforeTrig_h9a734506__0(vlSelf, 
                                                      "@(posedge top_tb.clk)");
        co_await vlSelfRef.__VtrigSched_h9a734506__0.trigger(0U, 
                                                             nullptr, 
                                                             "@(posedge top_tb.clk)", 
                                                             "/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 
                                                             125);
        vlSelfRef.top_tb__DOT__total_cycles = ((IData)(1U) 
                                               + vlSelfRef.top_tb__DOT__total_cycles);
        if (vlSelfRef.top_tb__DOT__hut__DOT__flush) {
            vlSelfRef.top_tb__DOT__squashes = ((IData)(1U) 
                                               + vlSelfRef.top_tb__DOT__squashes);
        } else if (vlSelfRef.top_tb__DOT__hut__DOT__stall) {
            vlSelfRef.top_tb__DOT__stalls = ((IData)(1U) 
                                             + vlSelfRef.top_tb__DOT__stalls);
        }
        if ((0U != vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__pc_i)) {
            vlSelfRef.top_tb__DOT__insn_exe = ((IData)(1U) 
                                               + vlSelfRef.top_tb__DOT__insn_exe);
        }
    }
    co_return;
}

VlCoroutine Vtop_tb___024root___eval_initial__TOP__Vtiming__1(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___eval_initial__TOP__Vtiming__1\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    while (VL_LIKELY(!vlSymsp->_vm_contextp__->gotFinish())) {
        co_await vlSelfRef.__VdlySched.delay(0x00000000000003e8ULL, 
                                             nullptr, 
                                             "/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 
                                             18);
        vlSelfRef.top_tb__DOT__clk = (1U & (~ (IData)(vlSelfRef.top_tb__DOT__clk)));
    }
    co_return;
}

bool Vtop_tb___024root___trigger_anySet__act(const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___trigger_anySet__act\n"); );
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

void Vtop_tb___024root___nba_sequent__TOP__0(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___nba_sequent__TOP__0\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_3;
    __VdfgRegularize_h6e95ff9d_0_3 = 0;
    CData/*0:0*/ __VdfgRegularize_h6e95ff9d_0_4;
    __VdfgRegularize_h6e95ff9d_0_4 = 0;
    IData/*31:0*/ __VdfgRegularize_h6e95ff9d_0_8;
    __VdfgRegularize_h6e95ff9d_0_8 = 0;
    IData/*31:0*/ __Vdly__top_tb__DOT__counter;
    __Vdly__top_tb__DOT__counter = 0;
    CData/*7:0*/ __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0;
    __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0 = 0;
    IData/*17:0*/ __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0;
    __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0 = 0;
    CData/*0:0*/ __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0;
    __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0 = 0;
    CData/*7:0*/ __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1;
    __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1 = 0;
    IData/*17:0*/ __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1;
    __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1 = 0;
    CData/*0:0*/ __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1;
    __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1 = 0;
    CData/*7:0*/ __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2;
    __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2 = 0;
    IData/*17:0*/ __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2;
    __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2 = 0;
    CData/*0:0*/ __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2;
    __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2 = 0;
    CData/*7:0*/ __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3;
    __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3 = 0;
    IData/*17:0*/ __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3;
    __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3 = 0;
    CData/*0:0*/ __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3;
    __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3 = 0;
    CData/*0:0*/ __VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v0;
    __VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v0 = 0;
    IData/*31:0*/ __VdlyVal__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33;
    __VdlyVal__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33 = 0;
    CData/*4:0*/ __VdlyDim0__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33;
    __VdlyDim0__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33 = 0;
    CData/*0:0*/ __VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33;
    __VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33 = 0;
    // Body
    __Vdly__top_tb__DOT__counter = vlSelfRef.top_tb__DOT__counter;
    __VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v0 = 0U;
    __VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33 = 0U;
    __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0 = 0U;
    __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1 = 0U;
    __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2 = 0U;
    __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3 = 0U;
    if (vlSelfRef.top_tb__DOT__rst) {
        __VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v0 = 1U;
    } else if (((IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_regwren) 
                & (0U != (IData)(vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__rd_o)))) {
        __VdlyVal__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33 
            = ((0U == (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel))
                ? vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o
                : ((1U == (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel))
                    ? vlSelfRef.top_tb__DOT__hut__DOT__m_data_o
                    : ((2U == (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel))
                        ? ((IData)(4U) + vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__pc_i)
                        : vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o)));
        __VdlyDim0__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33 
            = vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__rd_o;
        __VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33 = 1U;
    }
    if (__VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v0) {
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[0U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[1U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[2U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[3U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[4U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[5U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[6U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[7U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[8U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[9U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[10U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[11U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[12U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[13U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[14U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[15U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[16U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[17U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[18U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[19U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[20U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[21U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[22U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[23U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[24U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[25U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[26U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[27U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[28U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[29U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[30U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[31U] = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[2U] = 0x01100000U;
    }
    if (__VdlySet__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33) {
        vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[__VdlyDim0__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33] 
            = __VdlyVal__top_tb__DOT__hut__DOT__register_file1__DOT__x__v33;
    }
    if ((0x23U == (0x0000007fU & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))) {
        if ((1U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_bytelane))) {
            __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0 
                = (0x000000ffU & vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_data);
            __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0 
                = (0x0003ffffU & ((vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o 
                                   - (IData)(0x01000000U)) 
                                  >> 2U));
            __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0 = 1U;
        }
        if ((2U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_bytelane))) {
            __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1 
                = (0x000000ffU & (vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_data 
                                  >> 8U));
            __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1 
                = (0x0003ffffU & ((vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o 
                                   - (IData)(0x01000000U)) 
                                  >> 2U));
            __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1 = 1U;
        }
        if ((4U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_bytelane))) {
            __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2 
                = (0x000000ffU & (vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_data 
                                  >> 0x10U));
            __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2 
                = (0x0003ffffU & ((vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o 
                                   - (IData)(0x01000000U)) 
                                  >> 2U));
            __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2 = 1U;
        }
        if ((8U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_bytelane))) {
            __VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3 
                = (vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_data 
                   >> 0x18U);
            __VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3 
                = (0x0003ffffU & ((vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o 
                                   - (IData)(0x01000000U)) 
                                  >> 2U));
            __VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3 = 1U;
        }
    }
    if (__VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0) {
        vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory[__VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0] 
            = ((0xffffff00U & vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory
                [__VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0]) 
               | (IData)(__VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v0));
    }
    if (__VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1) {
        vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory[__VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1] 
            = ((0xffff00ffU & vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory
                [__VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1]) 
               | ((IData)(__VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v1) 
                  << 8U));
    }
    if (__VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2) {
        vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory[__VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2] 
            = ((0xff00ffffU & vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory
                [__VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2]) 
               | ((IData)(__VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v2) 
                  << 0x00000010U));
    }
    if (__VdlySet__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3) {
        vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory[__VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3] 
            = ((0x00ffffffU & vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory
                [__VdlyDim0__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3]) 
               | ((IData)(__VdlyVal__top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory__v3) 
                  << 0x00000018U));
    }
    __Vdly__top_tb__DOT__counter = ((IData)(1U) + vlSelfRef.top_tb__DOT__counter);
    vlSelfRef.top_tb__DOT__hut__DOT__fetch1__DOT__pc 
        = ((IData)(vlSelfRef.top_tb__DOT__rst) ? 0x01000000U
            : ((IData)(vlSelfRef.top_tb__DOT__hut__DOT__jump_branch)
                ? vlSelfRef.top_tb__DOT__hut__DOT__f_pc
                : ((IData)(4U) + vlSelfRef.top_tb__DOT__hut__DOT__f_pc)));
    vlSelfRef.top_tb__DOT__rst = VL_GTS_III(32, 2U, vlSelfRef.top_tb__DOT__counter);
    if (VL_UNLIKELY(((0x00002710U <= vlSelfRef.top_tb__DOT__counter)))) {
        VL_WRITEF_NX("========== Simulation TIMEOUT!!! ==========\n",0);
        VL_FINISH_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 98, "");
    }
    vlSelfRef.top_tb__DOT__counter = __Vdly__top_tb__DOT__counter;
    vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__pc_i 
        = (vlSelfRef.top_tb__DOT__hut__DOT__fetch1__DOT__pc 
           & (- (IData)((1U & (~ (IData)(vlSelfRef.top_tb__DOT__rst))))));
    vlSelfRef.top_tb__DOT__hut__DOT__f_insn = 0U;
    if (vlSelfRef.top_tb__DOT__rst) {
        vlSelfRef.top_tb__DOT__hut__DOT__f_insn = 0U;
    } else if (VL_LIKELY((((0x01000000U <= vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__pc_i) 
                           & (0x01100000U > ((IData)(3U) 
                                             + vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__pc_i)))))) {
        vlSelfRef.top_tb__DOT__hut__DOT__f_insn = vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory
            [(0x0003ffffU & ((vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__pc_i 
                              - (IData)(0x01000000U)) 
                             >> 2U))];
    } else {
        vlSelfRef.top_tb__DOT__hut__DOT__f_insn = 0xdeadbeefU;
        VL_WRITEF_NX("IMEMORY: 00B read @0x%08h (mapped 0x%08h)\n",2
                     , '#',32,vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__pc_i
                     , '#',32,((vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__pc_i 
                                - (IData)(0x01000000U)) 
                               >> 2U));
    }
    vlSelfRef.top_tb__DOT__hut__DOT__c_pcsel = ((1U 
                                                 & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                    >> 6U)) 
                                                && ((1U 
                                                     & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                        >> 5U)) 
                                                    && ((1U 
                                                         & (~ 
                                                            (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                             >> 4U))) 
                                                        && ((1U 
                                                             & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                >> 2U)) 
                                                            && ((1U 
                                                                 & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                    >> 1U)) 
                                                                && (1U 
                                                                    & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))))));
    vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__rd_o 
        = (0x0000001fU & ((vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                           >> 7U) & (- (IData)(((0x23U 
                                                 != 
                                                 (0x0000007fU 
                                                  & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) 
                                                & (0x63U 
                                                   != 
                                                   (0x0000007fU 
                                                    & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)))))));
    vlSelfRef.top_tb__DOT__hut__DOT__c_rs2sel = ((1U 
                                                  & (~ 
                                                     (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                      >> 6U))) 
                                                 && ((1U 
                                                      & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                         >> 5U)) 
                                                     && ((1U 
                                                          & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                             >> 4U)) 
                                                         && ((1U 
                                                              & (~ 
                                                                 (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                  >> 3U))) 
                                                             && ((1U 
                                                                  & (~ 
                                                                     (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                      >> 2U))) 
                                                                 && ((1U 
                                                                      & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                         >> 1U)) 
                                                                     && (1U 
                                                                         & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)))))));
    __VdfgRegularize_h6e95ff9d_0_3 = ((((- (IData)(
                                                   (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                    >> 0x0000001fU))) 
                                        << 0x0000000cU) 
                                       | (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                          >> 0x00000014U)) 
                                      & (- (IData)(
                                                   (3U 
                                                    == 
                                                    (3U 
                                                     & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)))));
    __VdfgRegularize_h6e95ff9d_0_8 = (0xfffff000U & 
                                      (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                       & (- (IData)(
                                                    (3U 
                                                     == 
                                                     (3U 
                                                      & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))))));
    if ((0x00000040U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
        vlSelfRef.top_tb__DOT__hut__DOT__c_regwren 
            = ((1U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                      >> 5U)) && ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                            >> 4U))) 
                                  && ((1U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                             >> 2U)) 
                                      && ((1U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                 >> 1U)) 
                                          && (1U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)))));
        if ((0x00000020U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
            if ((0x00000010U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
                vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
            } else if ((4U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                if ((2U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                    if ((1U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                        vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 2U;
                        vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0U;
                    } else {
                        vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
                        vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
                    }
                } else {
                    vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
                    vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
                }
            } else {
                vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
                vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
            }
        } else {
            vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
            vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
        }
        vlSelfRef.top_tb__DOT__hut__DOT__c_rs1sel = 
            ((1U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                    >> 5U)) && ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                          >> 4U))) 
                                && ((1U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                           >> 2U)) 
                                    && ((1U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                               >> 1U)) 
                                        && (1U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)))));
        vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__imm_o 
            = ((- (IData)((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                    >> 4U))))) & ((
                                                   (8U 
                                                    & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                    ? 
                                                   ((((- (IData)(
                                                                 (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                  >> 0x0000001fU))) 
                                                      << 0x00000014U) 
                                                     | ((((0x000001feU 
                                                           & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                              >> 0x0000000bU)) 
                                                          | (1U 
                                                             & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                >> 0x00000014U))) 
                                                         << 0x0000000bU) 
                                                        | (0x000007feU 
                                                           & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                              >> 0x00000014U)))) 
                                                    & (- (IData)(
                                                                 (7U 
                                                                  == 
                                                                  (7U 
                                                                   & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)))))
                                                    : 
                                                   ((4U 
                                                     & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                     ? __VdfgRegularize_h6e95ff9d_0_3
                                                     : 
                                                    ((((- (IData)(
                                                                  (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                   >> 0x0000001fU))) 
                                                       << 0x0000000cU) 
                                                      | ((0x00000800U 
                                                          & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                             << 4U)) 
                                                         | ((0x000007e0U 
                                                             & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                >> 0x00000014U)) 
                                                            | (0x0000001eU 
                                                               & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                  >> 7U))))) 
                                                     & (- (IData)(
                                                                  (3U 
                                                                   == 
                                                                   (3U 
                                                                    & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))))))) 
                                                  & (- (IData)(
                                                               (1U 
                                                                & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                                   >> 5U))))));
    } else if ((0x00000020U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
        vlSelfRef.top_tb__DOT__hut__DOT__c_regwren 
            = ((1U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                      >> 4U)) && ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                            >> 3U))) 
                                  && ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                >> 2U))) 
                                      && ((1U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                 >> 1U)) 
                                          && (1U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)))));
        vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
        if ((0x00000010U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
            vlSelfRef.top_tb__DOT__hut__DOT__c_alusel 
                = ((8U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                    ? 0x0fU : ((4U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                ? 0x0fU : ((2U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                            ? ((1U 
                                                & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                ? (
                                                   (0x00004000U 
                                                    & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                    ? 
                                                   ((0x00002000U 
                                                     & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                     ? 
                                                    ((0x00001000U 
                                                      & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                      ? 2U
                                                      : 3U)
                                                     : 
                                                    ((0x00001000U 
                                                      & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                      ? 
                                                     ((0x40000000U 
                                                       & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                       ? 7U
                                                       : 6U)
                                                      : 4U))
                                                    : 
                                                   ((0x00002000U 
                                                     & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                     ? 
                                                    ((0x00001000U 
                                                      & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                      ? 9U
                                                      : 8U)
                                                     : 
                                                    ((0x00001000U 
                                                      & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                      ? 5U
                                                      : 
                                                     ((0x40000000U 
                                                       & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                       ? 1U
                                                       : 0U))))
                                                : 0x0fU)
                                            : 0x0fU)));
            vlSelfRef.top_tb__DOT__hut__DOT__c_rs1sel 
                = ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                             >> 3U))) && ((1U & (~ 
                                                 (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                  >> 2U))) 
                                          && ((1U & 
                                               (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                >> 1U)) 
                                              && (1U 
                                                  & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))));
            vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__imm_o 
                = ((- (IData)((IData)((4U == (0x0000000cU 
                                              & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))))) 
                   & __VdfgRegularize_h6e95ff9d_0_8);
        } else {
            vlSelfRef.top_tb__DOT__hut__DOT__c_alusel 
                = ((8U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                    ? 0x0fU : ((4U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                ? 0x0fU : ((2U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                            ? ((1U 
                                                & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                                                ? 0U
                                                : 0x0fU)
                                            : 0x0fU)));
            vlSelfRef.top_tb__DOT__hut__DOT__c_rs1sel 
                = ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                             >> 3U))) && ((1U & (~ 
                                                 (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                  >> 2U))) 
                                          && ((1U & 
                                               (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                >> 1U)) 
                                              && (1U 
                                                  & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))));
            vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__imm_o 
                = ((((- (IData)((vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                 >> 0x0000001fU))) 
                     << 0x0000000cU) | ((0x00000fe0U 
                                         & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                            >> 0x00000014U)) 
                                        | (0x0000001fU 
                                           & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                              >> 7U)))) 
                   & (- (IData)((IData)((3U == (0x0000000fU 
                                                & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))))));
        }
    } else {
        vlSelfRef.top_tb__DOT__hut__DOT__c_regwren 
            = ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                         >> 4U))) && ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                >> 3U))) 
                                      && ((1U & (~ 
                                                 (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                  >> 2U))) 
                                          && ((1U & 
                                               (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                >> 1U)) 
                                              && (1U 
                                                  & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)))));
        if ((0x00000010U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
            vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
            vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
            vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__imm_o 
                = (((4U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                     ? __VdfgRegularize_h6e95ff9d_0_8
                     : __VdfgRegularize_h6e95ff9d_0_3) 
                   & (- (IData)((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                          >> 3U))))));
        } else {
            if ((8U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
                vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
            } else if ((4U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
                vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
            } else if ((2U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                if ((1U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                    vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 1U;
                    vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0U;
                } else {
                    vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
                    vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
                }
            } else {
                vlSelfRef.top_tb__DOT__hut__DOT__c_wbsel = 0U;
                vlSelfRef.top_tb__DOT__hut__DOT__c_alusel = 0x0fU;
            }
            vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__imm_o 
                = (__VdfgRegularize_h6e95ff9d_0_3 & 
                   ((- (IData)((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                         >> 3U))))) 
                    & (- (IData)((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                           >> 2U)))))));
        }
        vlSelfRef.top_tb__DOT__hut__DOT__c_rs1sel = 
            ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                       >> 4U))) && ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                              >> 3U))) 
                                    && ((1U & (~ (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                  >> 2U))) 
                                        && ((1U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                   >> 1U)) 
                                            && (1U 
                                                & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)))));
    }
    vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5 = ((0x17U 
                                                 != 
                                                 (0x0000007fU 
                                                  & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) 
                                                & (0x37U 
                                                   != 
                                                   (0x0000007fU 
                                                    & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)));
    vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
        = ((IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_rs1sel)
            ? vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__pc_i
            : vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x
           [(0x0000001fU & ((vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                             >> 0x0000000fU) & (- (IData)((IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5)))))]);
    vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i 
        = ((IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_rs2sel)
            ? vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x
           [(0x0000001fU & ((vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                             >> 0x00000014U) & (- (IData)(
                                                          ((0x13U 
                                                            != 
                                                            (0x0000007fU 
                                                             & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) 
                                                           & (IData)(vlSelfRef.__VdfgRegularize_h6e95ff9d_0_5))))))]
            : vlSelfRef.top_tb__DOT__hut__DOT__decode1__DOT__imm_o);
    vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_data = 0U;
    vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__breq_o 
        = ((0x63U == (0x0000007fU & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) 
           & (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
              == vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i));
    __VdfgRegularize_h6e95ff9d_0_4 = (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
                                      < vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i);
    vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__brlt_o 
        = ((0x63U == (0x0000007fU & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) 
           & (((6U == (7U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                             >> 0x0000000cU))) | (7U 
                                                  == 
                                                  (7U 
                                                   & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                                      >> 0x0000000cU))))
               ? (IData)(__VdfgRegularize_h6e95ff9d_0_4)
               : (((vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
                    >> 0x0000001fU) > (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i 
                                       >> 0x0000001fU)) 
                  | (((vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
                       >> 0x0000001fU) >= (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i 
                                           >> 0x0000001fU)) 
                     & ((0x7fffffffU & vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i) 
                        < (0x7fffffffU & vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i))))));
    vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o 
        = ((8U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_alusel))
            ? (1U & (- (IData)((IData)(((0U == (6U 
                                                & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_alusel))) 
                                        & (IData)(__VdfgRegularize_h6e95ff9d_0_4))))))
            : ((4U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_alusel))
                ? ((2U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_alusel))
                    ? VL_SHIFTR_III(32,32,32, vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i, vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i)
                    : ((1U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_alusel))
                        ? VL_SHIFTL_III(32,32,32, vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i, vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i)
                        : (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
                           ^ vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i)))
                : ((2U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_alusel))
                    ? ((1U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_alusel))
                        ? (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
                           | vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i)
                        : (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
                           & vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i))
                    : ((1U & (IData)(vlSelfRef.top_tb__DOT__hut__DOT__c_alusel))
                        ? (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
                           - vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i)
                        : (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs1_i 
                           + vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i)))));
    vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_bytelane = 0U;
    if ((0x23U == (0x0000007fU & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))) {
        if ((0U == (7U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                          >> 0x0000000cU)))) {
            vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_data 
                = ((vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i 
                    << 0x00000018U) | ((0x00ff0000U 
                                        & (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i 
                                           << 0x00000010U)) 
                                       | ((0x0000ff00U 
                                           & (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i 
                                              << 8U)) 
                                          | (0x000000ffU 
                                             & vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i))));
            vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_bytelane 
                = (0x0000000fU & ((IData)(1U) << (3U 
                                                  & vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o)));
        } else if ((1U == (7U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                 >> 0x0000000cU)))) {
            vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_data 
                = ((vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i 
                    << 0x00000010U) | (0x0000ffffU 
                                       & vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i));
            vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_bytelane 
                = (0x0000000fU & ((IData)(3U) << (3U 
                                                  & vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o)));
        } else if ((2U == (7U & (vlSelfRef.top_tb__DOT__hut__DOT__f_insn 
                                 >> 0x0000000cU)))) {
            vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_data 
                = vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__bc__DOT__rs2_i;
            vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__con_to_mem_bytelane 
                = (0x0000000fU & ((IData)(0x0fU) << 
                                  (3U & vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o)));
        }
    }
    vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_to_con_data = 0U;
    vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data = 0U;
    vlSelfRef.top_tb__DOT__hut__DOT__m_data_o = 0U;
    if (vlSelfRef.top_tb__DOT__rst) {
        vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_to_con_data = 0U;
        vlSelfRef.top_tb__DOT__hut__DOT__m_data_o = 0U;
    } else if ((3U == (0x0000007fU & vlSelfRef.top_tb__DOT__hut__DOT__f_insn))) {
        vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_to_con_data 
            = vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__ram__DOT__main_memory
            [(0x0003ffffU & ((vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o 
                              - (IData)(0x01000000U)) 
                             >> 2U))];
        vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data 
            = VL_SHIFTR_III(32,32,32, vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_to_con_data, 
                            (0x00000018U & (vlSelfRef.top_tb__DOT__hut__DOT__e_alu1__DOT__res_o 
                                            << 3U)));
        vlSelfRef.top_tb__DOT__hut__DOT__m_data_o = 
            ((0x00004000U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
              ? ((0x00002000U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                  ? vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data
                  : ((0x00001000U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                      ? (0x0000ffffU & vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data)
                      : (0x000000ffU & vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data)))
              : ((0x00002000U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                  ? vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data
                  : ((0x00001000U & vlSelfRef.top_tb__DOT__hut__DOT__f_insn)
                      ? (((- (IData)((1U & (vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data 
                                            >> 0x0fU)))) 
                          << 0x00000010U) | (0x0000ffffU 
                                             & vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data))
                      : (((- (IData)((1U & (vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data 
                                            >> 7U)))) 
                          << 8U) | (0x000000ffU & vlSelfRef.top_tb__DOT__hut__DOT__memory1__DOT__mem_con__DOT__shifted_data)))));
    }
}

void Vtop_tb___024root___timing_ready(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___timing_ready\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    if ((4ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_hdef923d0__0.ready("@( (~ top_tb.rst))");
    }
    if ((2ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VtrigSched_h9a734506__0.ready("@(posedge top_tb.clk)");
    }
}

void Vtop_tb___024root___timing_resume(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___timing_resume\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Body
    vlSelfRef.__VtrigSched_hdef923d0__0.moveToResumeQueue(
                                                          "@( (~ top_tb.rst))");
    vlSelfRef.__VtrigSched_h9a734506__0.moveToResumeQueue(
                                                          "@(posedge top_tb.clk)");
    vlSelfRef.__VtrigSched_hdef923d0__0.resume("@( (~ top_tb.rst))");
    vlSelfRef.__VtrigSched_h9a734506__0.resume("@(posedge top_tb.clk)");
    if ((8ULL & vlSelfRef.__VactTriggered[0U])) {
        vlSelfRef.__VdlySched.resume();
    }
}

void Vtop_tb___024root___trigger_orInto__act_vec_vec(VlUnpacked<QData/*63:0*/, 1> &out, const VlUnpacked<QData/*63:0*/, 1> &in) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___trigger_orInto__act_vec_vec\n"); );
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
VL_ATTR_COLD void Vtop_tb___024root___dump_triggers__act(const VlUnpacked<QData/*63:0*/, 1> &triggers, const std::string &tag);
#endif  // VL_DEBUG

bool Vtop_tb___024root___eval_phase__act(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___eval_phase__act\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VactExecute;
    // Body
    {
        // Inlined CFunc: _eval_triggers_vec__act
        CData/*0:0*/ __Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_h874dd7ad__0;
        __Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_h874dd7ad__0 = 0;
        __Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_h874dd7ad__0 
            = (1U & (~ (IData)(vlSelfRef.top_tb__DOT__rst)));
        vlSelfRef.__VactTriggered[0U] = (QData)((IData)(
                                                        (((vlSelfRef.__VdlySched.awaitingCurrentTime() 
                                                           << 3U) 
                                                          | ((__Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_h874dd7ad__0 
                                                              != (IData)(vlSelfRef.__Vtrigprevexpr_h874dd7ad__1)) 
                                                             << 2U)) 
                                                         | ((((IData)(vlSelfRef.top_tb__DOT__clk) 
                                                              & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__top_tb__DOT__clk__0))) 
                                                             << 1U) 
                                                            | ((~ (IData)(vlSelfRef.top_tb__DOT__clk)) 
                                                               & (IData)(vlSelfRef.__Vtrigprevexpr___TOP__top_tb__DOT__clk__0))))));
        vlSelfRef.__Vtrigprevexpr___TOP__top_tb__DOT__clk__0 
            = vlSelfRef.top_tb__DOT__clk;
        vlSelfRef.__Vtrigprevexpr_h874dd7ad__1 = __Vinline_0__eval_triggers_vec__act___Vtrigprevexpr_h874dd7ad__0;
    }
    Vtop_tb___024root___timing_ready(vlSelf);
    Vtop_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VactTriggered, vlSelfRef.__VactTriggeredAcc);
#ifdef VL_DEBUG
    if (VL_UNLIKELY(vlSymsp->_vm_contextp__->debug())) {
        Vtop_tb___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
    }
#endif
    Vtop_tb___024root___trigger_orInto__act_vec_vec(vlSelfRef.__VnbaTriggered, vlSelfRef.__VactTriggered);
    __VactExecute = Vtop_tb___024root___trigger_anySet__act(vlSelfRef.__VactTriggered);
    if (__VactExecute) {
        vlSelfRef.__VactTriggeredAcc.fill(0ULL);
        Vtop_tb___024root___timing_resume(vlSelf);
    }
    return (__VactExecute);
}

bool Vtop_tb___024root___eval_phase__inact(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___eval_phase__inact\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VinactExecute;
    // Body
    __VinactExecute = vlSelfRef.__VdlySched.awaitingZeroDelay();
    if (__VinactExecute) {
        VL_FATAL_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 14, "", "ZERODLY: Design Verilated with '--no-sched-zero-delay', but #0 delay executed at runtime");
    }
    return (__VinactExecute);
}

void Vtop_tb___024root___trigger_clear__act(VlUnpacked<QData/*63:0*/, 1> &out) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___trigger_clear__act\n"); );
    // Locals
    IData/*31:0*/ n;
    // Body
    n = 0U;
    do {
        out[n] = 0ULL;
        n = ((IData)(1U) + n);
    } while ((1U > n));
}

bool Vtop_tb___024root___eval_phase__nba(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___eval_phase__nba\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    CData/*0:0*/ __VnbaExecute;
    // Body
    __VnbaExecute = Vtop_tb___024root___trigger_anySet__act(vlSelfRef.__VnbaTriggered);
    if (__VnbaExecute) {
        {
            // Inlined CFunc: _eval_nba
            if ((2ULL & vlSelfRef.__VnbaTriggered[0U])) {
                Vtop_tb___024root___nba_sequent__TOP__0(vlSelf);
                vlSelfRef.__Vm_traceActivity[1U] = 1U;
            }
            if ((1ULL & vlSelfRef.__VnbaTriggered[0U])) {
                {
                    // Inlined CFunc: _nba_sequent__TOP__1
                    IData/*31:0*/ __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__ecall_delay_cnt;
                    __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__ecall_delay_cnt = 0;
                    IData/*31:0*/ __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__program_delay_cnt;
                    __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__program_delay_cnt = 0;
                    __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__ecall_delay_cnt 
                        = vlSelfRef.top_tb__DOT__ecall_delay_cnt;
                    __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__program_delay_cnt 
                        = vlSelfRef.top_tb__DOT__program_delay_cnt;
                    if ((0x00000073U == vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                        __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__ecall_delay_cnt = 5U;
                    } else if (VL_LTS_III(32, 1U, vlSelfRef.top_tb__DOT__ecall_delay_cnt)) {
                        __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__ecall_delay_cnt 
                            = (vlSelfRef.top_tb__DOT__ecall_delay_cnt 
                               - (IData)(1U));
                    } else if (VL_UNLIKELY(((1U == vlSelfRef.top_tb__DOT__ecall_delay_cnt)))) {
                        VL_WRITEF_NX("========== Simulation Completed! ==========\n",0);
                        __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__ecall_delay_cnt = 0U;
                        if (VL_UNLIKELY(((1U == vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[1U])))) {
                            VL_WRITEF_NX("Test Passed\n",0);
                            vlSelfRef.top_tb__DOT__cpi 
                                = (VL_LTS_III(32, 0U, 
                                              ((vlSelfRef.top_tb__DOT__total_cycles 
                                                - vlSelfRef.top_tb__DOT__stalls) 
                                               - vlSelfRef.top_tb__DOT__squashes))
                                    ? (VL_ISTOR_D_I(32, vlSelfRef.top_tb__DOT__total_cycles) 
                                       / VL_ISTOR_D_I(32, vlSelfRef.top_tb__DOT__insn_exe))
                                    : 0.0);
                            VL_WRITEF_NX("\n===========================================\n       PIPELINE PERFORMANCE METRICS       \n===========================================\nTotal Cycles : %0d\nStalls       : %0d\nSquashes     : %0d\nFinal CPI    : %0.2f\n===========================================\n\n",4
                                         , '~',32,vlSelfRef.top_tb__DOT__total_cycles
                                         , '~',32,vlSelfRef.top_tb__DOT__stalls
                                         , '~',32,vlSelfRef.top_tb__DOT__squashes
                                         , 'D',vlSelfRef.top_tb__DOT__cpi);
                        } else {
                            VL_WRITEF_NX("Test Failed\n",0);
                        }
                        VL_WRITEF_NX("========== Terminating Simulation due to ecall ==========\n",0);
                        VL_FINISH_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 63, "");
                    }
                    if ((((IData)(vlSelfRef.top_tb__DOT__is_program) 
                          & (0x01100000U == vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[2U])) 
                         & (0U == vlSelfRef.top_tb__DOT__program_delay_cnt))) {
                        __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__program_delay_cnt = 5U;
                    } else if (VL_LTS_III(32, 1U, vlSelfRef.top_tb__DOT__program_delay_cnt)) {
                        __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__program_delay_cnt 
                            = (vlSelfRef.top_tb__DOT__program_delay_cnt 
                               - (IData)(1U));
                    } else if (VL_UNLIKELY(((1U == vlSelfRef.top_tb__DOT__program_delay_cnt)))) {
                        VL_WRITEF_NX("========== Simulation Completed! ==========\n",0);
                        __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__program_delay_cnt = 0U;
                        if (VL_UNLIKELY(((1U == vlSelfRef.top_tb__DOT__hut__DOT__register_file1__DOT__x[15U])))) {
                            VL_WRITEF_NX("Test Passed\n",0);
                            vlSelfRef.top_tb__DOT__cpi 
                                = (VL_LTS_III(32, 0U, 
                                              ((vlSelfRef.top_tb__DOT__total_cycles 
                                                - vlSelfRef.top_tb__DOT__stalls) 
                                               - vlSelfRef.top_tb__DOT__squashes))
                                    ? (VL_ISTOR_D_I(32, vlSelfRef.top_tb__DOT__total_cycles) 
                                       / VL_ISTOR_D_I(32, vlSelfRef.top_tb__DOT__insn_exe))
                                    : 0.0);
                            VL_WRITEF_NX("\n===========================================\n       PIPELINE PERFORMANCE METRICS       \n===========================================\nTotal Cycles : %0d\nStalls       : %0d\nSquashes     : %0d\nFinal CPI    : %0.2f\n===========================================\n\n",4
                                         , '~',32,vlSelfRef.top_tb__DOT__total_cycles
                                         , '~',32,vlSelfRef.top_tb__DOT__stalls
                                         , '~',32,vlSelfRef.top_tb__DOT__squashes
                                         , 'D',vlSelfRef.top_tb__DOT__cpi);
                        } else {
                            VL_WRITEF_NX("Test Failed\n",0);
                        }
                        VL_WRITEF_NX("========== Terminating Simulation due to program completion ==========\n",0);
                        VL_FINISH_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 83, "");
                    }
                    vlSelfRef.top_tb__DOT__ecall_delay_cnt 
                        = __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__ecall_delay_cnt;
                    vlSelfRef.top_tb__DOT__program_delay_cnt 
                        = __Vinline_0__eval_nba___Vinline_0__nba_sequent__TOP__1___Vdly__top_tb__DOT__program_delay_cnt;
                    if ((0x00008067U == vlSelfRef.top_tb__DOT__hut__DOT__f_insn)) {
                        vlSelfRef.top_tb__DOT__is_program = 1U;
                    }
                }
            }
        }
        Vtop_tb___024root___trigger_clear__act(vlSelfRef.__VnbaTriggered);
    }
    return (__VnbaExecute);
}

void Vtop_tb___024root___eval(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___eval\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    IData/*31:0*/ __VnbaIterCount;
    // Body
    __VnbaIterCount = 0U;
    do {
        if (VL_UNLIKELY(((0x00002710U < __VnbaIterCount)))) {
#ifdef VL_DEBUG
            Vtop_tb___024root___dump_triggers__act(vlSelfRef.__VnbaTriggered, "nba"s);
#endif
            VL_FATAL_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 14, "", "DIDNOTCONVERGE: NBA region did not converge after '--converge-limit' of 10000 tries");
        }
        __VnbaIterCount = ((IData)(1U) + __VnbaIterCount);
        vlSelfRef.__VinactIterCount = 0U;
        do {
            if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VinactIterCount)))) {
                VL_FATAL_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 14, "", "DIDNOTCONVERGE: Inactive region did not converge after '--converge-limit' of 10000 tries");
            }
            vlSelfRef.__VinactIterCount = ((IData)(1U) 
                                           + vlSelfRef.__VinactIterCount);
            vlSelfRef.__VactIterCount = 0U;
            do {
                if (VL_UNLIKELY(((0x00002710U < vlSelfRef.__VactIterCount)))) {
#ifdef VL_DEBUG
                    Vtop_tb___024root___dump_triggers__act(vlSelfRef.__VactTriggered, "act"s);
#endif
                    VL_FATAL_MT("/eecs/home/uw0417/eecs4201_dblVision/verif/top_tb.sv", 14, "", "DIDNOTCONVERGE: Active region did not converge after '--converge-limit' of 10000 tries");
                }
                vlSelfRef.__VactIterCount = ((IData)(1U) 
                                             + vlSelfRef.__VactIterCount);
                vlSelfRef.__VactPhaseResult = Vtop_tb___024root___eval_phase__act(vlSelf);
            } while (vlSelfRef.__VactPhaseResult);
            vlSelfRef.__VinactPhaseResult = Vtop_tb___024root___eval_phase__inact(vlSelf);
        } while (vlSelfRef.__VinactPhaseResult);
        vlSelfRef.__VnbaPhaseResult = Vtop_tb___024root___eval_phase__nba(vlSelf);
    } while (vlSelfRef.__VnbaPhaseResult);
}

void Vtop_tb___024root____VbeforeTrig_hdef923d0__0(Vtop_tb___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root____VbeforeTrig_hdef923d0__0\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    CData/*0:0*/ __Vtrigprevexpr_h874dd7ad__0;
    __Vtrigprevexpr_h874dd7ad__0 = 0;
    // Body
    __Vtrigprevexpr_h874dd7ad__0 = (1U & (~ (IData)(vlSelfRef.top_tb__DOT__rst)));
    __VTmp[0U] = (QData)((IData)((((IData)(__Vtrigprevexpr_h874dd7ad__0) 
                                   != (IData)(vlSelfRef.__Vtrigprevexpr_h874dd7ad__1)) 
                                  << 2U)));
    vlSelfRef.__Vtrigprevexpr_h874dd7ad__1 = __Vtrigprevexpr_h874dd7ad__0;
    if ((4ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_hdef923d0__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

void Vtop_tb___024root____VbeforeTrig_h9a734506__0(Vtop_tb___024root* vlSelf, const char* __VeventDescription) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root____VbeforeTrig_h9a734506__0\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
    // Locals
    VlUnpacked<QData/*63:0*/, 1> __VTmp;
    // Body
    __VTmp[0U] = (QData)((IData)((((IData)(vlSelfRef.top_tb__DOT__clk) 
                                   & (~ (IData)(vlSelfRef.__Vtrigprevexpr___TOP__top_tb__DOT__clk__0))) 
                                  << 1U)));
    vlSelfRef.__Vtrigprevexpr___TOP__top_tb__DOT__clk__0 
        = vlSelfRef.top_tb__DOT__clk;
    if ((2ULL & __VTmp[0U])) {
        vlSelfRef.__VtrigSched_h9a734506__0.ready(__VeventDescription);
    }
    vlSelfRef.__VactTriggeredAcc[0U] = (vlSelfRef.__VactTriggeredAcc[0U] 
                                        | __VTmp[0U]);
}

#ifdef VL_DEBUG
void Vtop_tb___024root___eval_debug_assertions(Vtop_tb___024root* vlSelf) {
    VL_DEBUG_IF(VL_DBG_MSGF("+    Vtop_tb___024root___eval_debug_assertions\n"); );
    Vtop_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    auto& vlSelfRef = std::ref(*vlSelf).get();
}
#endif  // VL_DEBUG
