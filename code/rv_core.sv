/*
 * Module: rv_core
 *
 * Description: Top level module that will contain sub-module instantiations.
 *
 * Inputs:
 * 1) clk
 * 2) reset signal
 */

`include "constants.svh"

module rv_core #(
  parameter int AWIDTH = 32,
  parameter int DWIDTH = 32
)(
  input logic clk,
  input logic reset,
  output logic busy
);

    // ---------- FETCH STAGE ----------- //
    // Logic hole 1 (LH1) : In fetch, determining next PC on a jump/branch
    //               that will feed into jump_branch_i port in fetch module.
    //               No changes are necessary in fetch logic (fetch.sv)
    // fetch signals
    logic [AWIDTH-1:0] f_pc, pc;
    logic [DWIDTH-1:0] f_insn;
    logic pc_en;
    logic stall, flush;
    logic jump_branch; //jump/branch signal to fetch
    logic [AWIDTH-1:0] redirect_pc; //pc on jump/branch
    logic [DWIDTH-1:0] ex_rs1_fwd, ex_rs2_fwd, wb_data; //forwarding signals

    assign redirect_pc = (id_ex_opcode == `I_TYPE_JALR) ? ((ex_rs1_fwd + id_ex_imm) & {{(AWIDTH-1){1'b1}}, 1'b0}): (id_ex_pc + id_ex_imm); //calculates pc for jalr and branch inst
    assign f_pc = jump_branch ? redirect_pc : pc;
    assign jump_branch = ((id_ex_opcode == `B_TYPE) && e_brtaken) || (id_ex_opcode == `J_TYPE) || (id_ex_opcode == `I_TYPE_JALR);
    
    // stall and flush logic instantiation
    // For stage 1, you do not need to modify this
    stall_flush_logic stall_flush (
        .hazard_i(load_use_stall || mul_wait),
        .br_jump_i(jump_branch),
        .pc_en_o(pc_en),
        .stall_o(stall),
        .flush_o(flush)
    );

    // fetch instantiation
    fetch #(
        .AWIDTH(32),
        .DWIDTH(32),
        .BASEADDR(32'h01000000)
    ) fetch1 (
        .clk(clk),
        .rst(reset),
        .next_pc_i(f_pc),
        .pc_en_i(pc_en),
        .jump_branch_i(jump_branch/*LH1???*/),
        .pc_o(pc),
        .insn_o()
    );

    // IF/ID pipeline registers
    logic [AWIDTH-1:0] if_id_pc; //pc
    logic [DWIDTH-1:0] if_id_insn; //instruction

    always_ff @(posedge clk) begin
      if (reset) begin
        if_id_pc   <= '0;
        if_id_insn <= `NOP;
      end else if (flush) begin
        if_id_pc   <= '0;
        if_id_insn <= `NOP; // discard the sequential-path instruction
      end else if (!stall) begin
        if_id_pc   <= pc;
        if_id_insn <= f_insn;
      end
    end


    // ---------- DECODE STAGE ---------- //
    // decode signals
    logic [6:0] d_opcode;
    logic [4:0] d_rd;
    logic [4:0] d_rs1;
    logic [4:0] d_rs2;
    logic [6:0] d_funct7;
    logic [2:0] d_funct3;
    logic [4:0] d_shamt; //shift amount (slli, srli, srai)
    logic [DWIDTH-1:0] d_imm;
    logic [DWIDTH-1:0] d_insn;
    logic [AWIDTH-1:0] d_pc;

    assign d_insn = if_id_insn;
    assign d_pc = if_id_pc;

    // Logic hole 2 (LH2): Please see decode.sv for details on LH2
    // decode instantiation
    decode #(
        .AWIDTH(32),
        .DWIDTH(32)
    ) decode1 (
        .clk(clk),
        .rst(reset),
        .insn_i(d_insn),
        .pc_i(d_pc),
        .pc_o(),
        .insn_o(),
        .opcode_o(d_opcode),
        .rd_o(d_rd),
        .rs1_o(d_rs1),
        .rs2_o(d_rs2),
        .funct7_o(d_funct7),
        .funct3_o(d_funct3),
        .shamt_o(),
        .imm_o()
    );

    // immediate generator signals
    logic [DWIDTH - 1:0] igen_imm;
    assign d_imm = igen_imm;
    assign d_shamt = igen_imm[4:0];

    // Logic hole 3 (LH3): Please see igen.sv for details on LH3
    // immediate generator instantiation
    igen #(
        .DWIDTH(32)
    ) igen1 (
        .opcode_i(d_opcode),
        .insn_i(d_insn),
        .imm_o(igen_imm)
    );

    // ---------- CONTROL --------------- //
    // Logic hole 4 (LH4): Please see control.sv for details on LH4
    // control signals
    wire c_pcsel;
    wire c_immsel;
    wire c_regwren;
    wire c_rs1sel;
    wire c_rs2sel;
    wire c_memren;
    wire c_memwren;
    wire [1:0] c_wbsel;
    wire [3:0] c_alusel;
    logic m_signal; // signal to indicate if instruction is multiply/divide instruction
    
    // control instantiation
    control #(
        .DWIDTH(32)
    ) control1 (
        .insn_i(d_insn),
        .opcode_i(d_opcode),
        .funct7_i(d_funct7),
        .funct3_i(d_funct3),
        .pcsel_o(c_pcsel),
        .immsel_o(c_immsel),
        .regwren_o(c_regwren),
        .rs1sel_o(c_rs1sel),
        .rs2sel_o(c_rs2sel),
        .memren_o(c_memren),
        .memwren_o(c_memwren),
        .wbsel_o(c_wbsel),
        .alusel_o(c_alusel),
        .m_signal(m_signal)
    );

    //load-use detection unit
    logic load_use_stall;
    load_use_detection_unit load_use_detection_unit1 (
        .d_opcode(d_opcode),
        .id_ex_rd(id_ex_rd),
        .d_rs1(d_rs1),
        .d_rs2(d_rs2),
        .id_ex_memren(id_ex_memren),
        .load_use_stall(load_use_stall)
    );

    //ID/EX pipeline registers
    logic [AWIDTH-1:0] id_ex_pc;
    logic [DWIDTH-1:0] id_ex_insn;
    logic [DWIDTH-1:0] id_ex_rs1data;
    logic [DWIDTH-1:0] id_ex_rs2data;
    logic [6:0] id_ex_opcode;
    logic [4:0] id_ex_rd;
    logic [4:0] id_ex_rs1;
    logic [4:0] id_ex_rs2;
    logic [6:0] id_ex_funct7;
    logic [2:0] id_ex_funct3;
    logic [DWIDTH-1:0] id_ex_imm;
    logic [3:0] id_ex_alusel;
    logic id_ex_regwren;
    logic id_ex_rs1sel;
    logic id_ex_rs2sel;
    logic [1:0] id_ex_wbsel;
    logic id_ex_memren;
    logic id_ex_memwren;
    logic id_ex_m_signal;

    always_ff @(posedge clk) begin
      if (reset) begin
        id_ex_pc       <= '0;
        id_ex_insn     <= `NOP;
        id_ex_rs1data  <= '0;
        id_ex_rs2data  <= '0;
        id_ex_opcode   <= '0;
        id_ex_rd       <= '0;
        id_ex_rs1      <= '0;
        id_ex_rs2      <= '0;
        id_ex_funct7   <= '0;
        id_ex_funct3   <= '0;
        id_ex_imm      <= '0;
        id_ex_alusel   <= '0;
        id_ex_regwren  <= 1'b0;
        id_ex_rs1sel   <= 1'b0;
        id_ex_rs2sel   <= 1'b0;
        id_ex_wbsel    <= '0;
        id_ex_memren   <= 1'b0;
        id_ex_memwren  <= 1'b0;
        id_ex_m_signal <= 1'b0;
      end else if (mul_wait) begin
        //do nothing, stall the pipeline until mul/div is done
      end else if (stall||flush) begin
        id_ex_insn <= `NOP;
        id_ex_opcode <= '0;
        id_ex_regwren <= 1'b0;
        id_ex_memren <= 1'b0;
        id_ex_memwren <= 1'b0;
        id_ex_wbsel <= `WB_ALU;
        id_ex_alusel <= `ALU_NOP;
      end else begin
        id_ex_pc       <= d_pc;
        id_ex_insn     <= d_insn;
        id_ex_rs1data  <= r_rs1data;
        id_ex_rs2data  <= r_rs2data;
        id_ex_opcode   <= d_opcode;
        id_ex_rd       <= d_rd;
        id_ex_rs1      <= d_rs1;
        id_ex_rs2      <= d_rs2;
        id_ex_funct7   <= d_funct7;
        id_ex_funct3   <= d_funct3;
        id_ex_imm      <= d_imm;
        id_ex_alusel   <= c_alusel;
        id_ex_regwren  <= c_regwren;
        id_ex_rs1sel   <= c_rs1sel;
        id_ex_rs2sel   <= c_rs2sel;
        id_ex_wbsel    <= c_wbsel;
        id_ex_memren   <= c_memren;
        id_ex_memwren  <= c_memwren; 
        id_ex_m_signal <= m_signal;       
      end
    end

    // ---------- EXECUTE STAGE --------- //
    // execute signals
    logic [DWIDTH - 1:0] alu_A, alu_B, mux_B, e_res;
    logic e_brtaken;
    logic [DWIDTH-1:0] mul_result;
    logic mul_wait;
    assign mul_wait = is_mul_ex && !mul_done;

    // Logic hole 5 (LH5): Complete the logic to determine the inputs to the ALU
    //                     alu_A, mux_B, alu_B

    assign alu_A = id_ex_rs1sel ? id_ex_pc : ex_rs1_fwd;
    assign mux_B = id_ex_rs2sel ? ex_rs2_fwd : id_ex_imm;
    assign alu_B = mux_B;

    m_extension_unit #(
        .DWIDTH(DWIDTH)
    ) mul_unit (
        .clk(clk),
        .rst(reset),
        .start_i(mul_start),
        .opcode_i(id_ex_opcode),
        .funct7_i(id_ex_funct7),
        .funct3_i(id_ex_funct3),
        .rs1_i(ex_rs1_fwd),
        .rs2_i(ex_rs2_fwd),
        .busy_o(mul_busy),
        .done_o(mul_done),
        .res_o(mul_result)
    );

    forwarding_unit #(
        .DWIDTH ( DWIDTH )
    ) u_forwarding (
        .e_wb_wbsel(ex_mem_wbsel),
        .e_wb_pc(ex_mem_pc),
        .m_data_o(m_data_o),
        .e_wb_res(ex_mem_res),
        .e_wb_regwren(ex_mem_regwren),
        .e_wb_rd(ex_mem_rd),
        .m_wb_regwren(m_wb_regwren),
        .m_wb_rd(m_wb_rd),
        .wb_data(wb_data),
        .id_ex_rs1(id_ex_rs1),
        .id_ex_rs2(id_ex_rs2),
        .id_ex_rs1data(id_ex_rs1data),
        .id_ex_rs2data(id_ex_rs2data),
        .id_ex_rs2sel(id_ex_rs2sel),
        .id_ex_memwren(id_ex_memwren),
        .ex_rs1_fwd(ex_rs1_fwd), 
        .ex_rs2_fwd(ex_rs2_fwd)
    );

    // Logic hole 6 (LH6): Please see execute.sv for details on LH6
    // Execute instantiation
    alu #(
      .DWIDTH(DWIDTH),
      .AWIDTH(AWIDTH)
    ) e_alu1 (
      .pc_i(id_ex_pc),
      .rs1_i(alu_A),
      .rs2_i(alu_B),
      .funct3_i(id_ex_funct3),
      .funct7_i(id_ex_funct7),
      .opcode_i(id_ex_opcode),
      .imm_i(id_ex_imm),
      .alusel_i(id_ex_alusel),
      .res_o(e_res),
      .brtaken_o(e_brtaken)
    );

    //EX/MEM pipeline registers
    logic [AWIDTH-1:0] ex_mem_pc;
    logic [DWIDTH-1:0] ex_mem_res;
    logic [4:0] ex_mem_rd;
    logic [1:0] ex_mem_wbsel;
    logic ex_mem_regwren;
    logic [DWIDTH-1:0] ex_mem_store_data;
    logic [2:0] ex_mem_funct3;
    logic ex_mem_memren;
    logic ex_mem_memwren;
    logic [DWIDTH-1:0] execute_result;

    assign execute_result = (is_mul_ex && mul_done) ? mul_result : e_res;

    always_ff @(posedge clk) begin
      if (reset) begin
        ex_mem_pc          <= '0;
        ex_mem_res         <= '0;
        ex_mem_rd          <= '0;
        ex_mem_wbsel       <= '0;
        ex_mem_regwren     <= 1'b0;
        ex_mem_store_data  <= '0;
        ex_mem_funct3      <= '0;
        ex_mem_memren      <= 1'b0;
        ex_mem_memwren     <= 1'b0;
      end else if (mul_wait) begin
        ex_mem_regwren    <= 1'b0;
        ex_mem_memren     <= 1'b0;
        ex_mem_memwren    <= 1'b0;
        ex_mem_wbsel      <= `WB_ALU;
      end else begin
        ex_mem_pc          <= id_ex_pc;
        ex_mem_res         <= execute_result;
        ex_mem_rd          <= id_ex_rd;
        ex_mem_wbsel       <= id_ex_wbsel;
        ex_mem_regwren     <= id_ex_regwren;
        ex_mem_store_data  <= ex_rs2_fwd;
        ex_mem_funct3      <= id_ex_funct3;
        ex_mem_memren      <= id_ex_memren;
        ex_mem_memwren     <= id_ex_memwren;        
      end
    end

    /* logic for detecting multiply instructions */
    logic is_mul_ex;
    logic mul_start;
    logic mul_issued_q;
    logic mul_busy, mul_done;

    assign is_mul_ex =
    (id_ex_opcode == `R_TYPE) &&
    (id_ex_funct7 == `F7_M) &&
    (id_ex_funct3 <= 3'b011);

    assign mul_start = is_mul_ex && !mul_issued_q && !mul_busy;

    always_ff @(posedge clk) begin
      if (reset) begin
        mul_issued_q <= 1'b0;
      end else if (mul_done) begin
        mul_issued_q <= 1'b0;
      end else if (mul_start) begin
        mul_issued_q <= 1'b1;
      end
    end

    
    // ---------- MEMORY STAGE ---------- //
    logic insn_en;
    logic [DWIDTH-1:0] m_data_o;
    logic [DWIDTH-1:0] mem_data;

    // Read instruction from memory only if no reset.
    assign insn_en = 1'b1;
    assign mem_data = ex_mem_store_data;

    // Memory instantiation
    memory #(
        .AWIDTH(32),
        .DWIDTH(32),
        .OWIDTH(2),
        .BASE_ADDR(32'h01000000)
        ) memory1 (
        .clk(clk),
        .rst(reset),
        .pc_i(pc),
        .addr_i(ex_mem_res),
        .data_i(ex_mem_store_data),
        .funct3_i(ex_mem_funct3),
        .memren_i(ex_mem_memren),
        .memwren_i(ex_mem_memwren),
        .insnen_i(insn_en),
        .insn_o(f_insn),
        .data_o(m_data_o)
    );
    
    //MEM/WB pipeline registers
    logic [AWIDTH-1:0] m_wb_pc;
    logic [DWIDTH-1:0] m_wb_res;
    logic [4:0] m_wb_rd;
    logic [1:0] m_wb_wbsel;
    logic m_wb_regwren;
    logic m_wb_memren;
    logic m_wb_memwren;
    logic [DWIDTH-1:0] m_wb_memory_data;

    always_ff @(posedge clk) begin
      if (reset) begin
        m_wb_pc          <= '0;
        m_wb_res         <= '0;
        m_wb_rd          <= '0;
        m_wb_wbsel       <= '0;
        m_wb_regwren     <= 1'b0;
        m_wb_memren      <= 1'b0;
        m_wb_memwren     <= 1'b0;
        m_wb_memory_data <= '0;
      end else begin
        m_wb_pc          <= ex_mem_pc;
        m_wb_res         <= ex_mem_res;
        m_wb_rd          <= ex_mem_rd;
        m_wb_wbsel       <= ex_mem_wbsel;
        m_wb_regwren     <= ex_mem_regwren;
        m_wb_memren      <= ex_mem_memren;
        m_wb_memwren     <= ex_mem_memwren;
        m_wb_memory_data <= m_data_o;        
      end
    end

    // ---------- WRITEBACK STAGE ------- //
    // Logic hole 7 (LH7): Please see writeback.sv for details on LH7
    // write back instantiation
    writeback #(
      .DWIDTH(DWIDTH),
      .AWIDTH(AWIDTH)
    ) wb_wb1 (
      .pc_i(m_wb_pc),
      .alu_res_i(m_wb_res),
      .memory_data_i(m_wb_memory_data),
      .wbsel_i(m_wb_wbsel),
      .imm_i(d_imm),
      .writeback_data_o(wb_data)
    );

    // ---------- REGISTER FILE ------- //
    // register file signals
    logic [DWIDTH - 1:0] r_rs1data, r_rs2data;
    // Register file instantiation
    register_file #(
      .DWIDTH(DWIDTH)
    ) register_file1 (
      .clk(clk),
      .rst(reset),
      .rs1_i(d_rs1),
      .rs2_i(d_rs2),
      .rd_i(m_wb_rd),
      .datawb_i(wb_data),
      .regwren_i(m_wb_regwren),
      .rs1data_o(r_rs1data),
      .rs2data_o(r_rs2data)
    );

    // This is to get yosys to synthesize the design
    assign busy = (m_wb_regwren || m_wb_memren || m_wb_memwren);

endmodule : rv_core
