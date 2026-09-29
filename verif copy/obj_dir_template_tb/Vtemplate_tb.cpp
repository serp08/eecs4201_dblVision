// Verilated -*- C++ -*-
// DESCRIPTION: Verilator output: Model implementation (design independent parts)

#include "Vtemplate_tb__pch.h"
#include "verilated_vcd_c.h"

//============================================================
// Constructors

Vtemplate_tb::Vtemplate_tb(VerilatedContext* _vcontextp__, const char* _vcname__)
    : VerilatedModel{*_vcontextp__}
    , vlSymsp{new Vtemplate_tb__Syms(contextp(), _vcname__, this)}
    , rootp{&(vlSymsp->TOP)}
{
    // Register model with the context
    contextp()->addModel(this);
    contextp()->traceBaseModelCbAdd(
        [this](VerilatedTraceBaseC* tfp, int levels, int options) { traceBaseModel(tfp, levels, options); });
}

Vtemplate_tb::Vtemplate_tb(const char* _vcname__)
    : Vtemplate_tb(Verilated::threadContextp(), _vcname__)
{
}

//============================================================
// Destructor

Vtemplate_tb::~Vtemplate_tb() {
    delete vlSymsp;
}

//============================================================
// Evaluation function

#ifdef VL_DEBUG
void Vtemplate_tb___024root___eval_debug_assertions(Vtemplate_tb___024root* vlSelf);
#endif  // VL_DEBUG
void Vtemplate_tb___024root___eval_static(Vtemplate_tb___024root* vlSelf);
void Vtemplate_tb___024root___eval_initial(Vtemplate_tb___024root* vlSelf);
void Vtemplate_tb___024root___eval_settle(Vtemplate_tb___024root* vlSelf);
void Vtemplate_tb___024root___eval(Vtemplate_tb___024root* vlSelf);

void Vtemplate_tb::eval_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+++++TOP Evaluate Vtemplate_tb::eval_step\n"); );
#ifdef VL_DEBUG
    // Debug assertions
    Vtemplate_tb___024root___eval_debug_assertions(&(vlSymsp->TOP));
#endif  // VL_DEBUG
    vlSymsp->__Vm_activity = true;
    vlSymsp->__Vm_deleter.deleteAll();
    if (VL_UNLIKELY(!vlSymsp->__Vm_didInit)) {
        VL_DEBUG_IF(VL_DBG_MSGF("+ Initial\n"););
        Vtemplate_tb___024root___eval_static(&(vlSymsp->TOP));
        Vtemplate_tb___024root___eval_initial(&(vlSymsp->TOP));
        Vtemplate_tb___024root___eval_settle(&(vlSymsp->TOP));
        vlSymsp->__Vm_didInit = true;
    }
    VL_DEBUG_IF(VL_DBG_MSGF("+ Eval\n"););
    Vtemplate_tb___024root___eval(&(vlSymsp->TOP));
    // Evaluate cleanup
    Verilated::endOfEval(vlSymsp->__Vm_evalMsgQp);
}

void Vtemplate_tb::eval_end_step() {
    VL_DEBUG_IF(VL_DBG_MSGF("+eval_end_step Vtemplate_tb::eval_end_step\n"); );
#ifdef VM_TRACE
    // Tracing
    if (VL_UNLIKELY(vlSymsp->__Vm_dumping)) vlSymsp->_traceDump();
#endif  // VM_TRACE
}

//============================================================
// Events and timing
bool Vtemplate_tb::eventsPending() { return !vlSymsp->TOP.__VdlySched.empty() && !contextp()->gotFinish(); }

uint64_t Vtemplate_tb::nextTimeSlot() { return vlSymsp->TOP.__VdlySched.nextTimeSlot(); }

//============================================================
// Utilities

const char* Vtemplate_tb::name() const {
    return vlSymsp->name();
}

//============================================================
// Invoke final blocks

void Vtemplate_tb___024root___eval_final(Vtemplate_tb___024root* vlSelf);

VL_ATTR_COLD void Vtemplate_tb::final() {
    contextp()->executingFinal(true);
    Vtemplate_tb___024root___eval_final(&(vlSymsp->TOP));
    contextp()->executingFinal(false);
}

//============================================================
// Implementations of abstract methods from VerilatedModel

const char* Vtemplate_tb::hierName() const { return vlSymsp->name(); }
const char* Vtemplate_tb::modelName() const { return "Vtemplate_tb"; }
unsigned Vtemplate_tb::threads() const { return 1; }
void Vtemplate_tb::prepareClone() const { contextp()->prepareClone(); }
void Vtemplate_tb::atClone() const {
    contextp()->threadPoolpOnClone();
}
std::unique_ptr<VerilatedTraceConfig> Vtemplate_tb::traceConfig() const {
    return std::unique_ptr<VerilatedTraceConfig>{new VerilatedTraceConfig{false}};
};

//============================================================
// Trace configuration

void Vtemplate_tb___024root__trace_decl_types(VerilatedVcd* tracep);

void Vtemplate_tb___024root__trace_init_top(Vtemplate_tb___024root* vlSelf, VerilatedVcd* tracep);

VL_ATTR_COLD static void trace_init(void* voidSelf, VerilatedVcd* tracep, uint32_t code) {
    // Callback from tracep->open()
    Vtemplate_tb___024root* const __restrict vlSelf VL_ATTR_UNUSED = static_cast<Vtemplate_tb___024root*>(voidSelf);
    Vtemplate_tb__Syms* const __restrict vlSymsp VL_ATTR_UNUSED = vlSelf->vlSymsp;
    if (!vlSymsp->_vm_contextp__->calcUnusedSigs()) {
        VL_FATAL_MT(__FILE__, __LINE__, __FILE__,
            "Turning on wave traces requires Verilated::traceEverOn(true) call before time 0.");
    }
    vlSymsp->__Vm_baseCode = code;
    tracep->pushPrefix(vlSymsp->name(), VerilatedTracePrefixType::SCOPE_MODULE);
    Vtemplate_tb___024root__trace_decl_types(tracep);
    Vtemplate_tb___024root__trace_init_top(vlSelf, tracep);
    tracep->popPrefix();
}

VL_ATTR_COLD void Vtemplate_tb___024root__trace_register(Vtemplate_tb___024root* vlSelf, VerilatedVcd* tracep);

VL_ATTR_COLD void Vtemplate_tb::traceBaseModel(VerilatedTraceBaseC* tfp, int levels, int options) {
    (void)levels; (void)options;
    VerilatedVcdC* const stfp = dynamic_cast<VerilatedVcdC*>(tfp);
    if (VL_UNLIKELY(!stfp)) {
        vl_fatal(__FILE__, __LINE__, __FILE__,"'Vtemplate_tb::trace()' called on non-VerilatedVcdC object;"
            " use --trace-fst with VerilatedFst object, and --trace-vcd with VerilatedVcd object");
    }
    stfp->spTrace()->addModel(this);
    stfp->spTrace()->addInitCb(&trace_init, &(vlSymsp->TOP), name(), false, 18);
    Vtemplate_tb___024root__trace_register(&(vlSymsp->TOP), stfp->spTrace());
}
