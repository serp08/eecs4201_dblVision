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
    logic [0:0]jump_branch; //jump/branch signal to fetch
    logic [AWIDTH-1:0] redirect_pc; //pc on jump/branch
    logic [DWIDTH-1:0] ex_rs1_fwd, ex_rs2_fwd, e_wb_forward_value, wb_data; //forwarding signals


    // synthesis declarations:
    logic [6:0] id_ex_opcode;
    logic [4:0] id_ex_rd;
    logic [DWIDTH-1:0] id_ex_imm;
    logic [AWIDTH-1:0] id_ex_pc;
    logic id_ex_memren;

    logic e_brtaken;
    logic [DWIDTH - 1:0] r_rs1data, r_rs2data;

    logic [4:0] m_wb_rd;
    logic m_wb_regwren;


    logic load_use_stall; 

    assign redirect_pc = (id_ex_opcode == `I_TYPE_JALR) ? ((ex_rs1_fwd + id_ex_imm) & {{(AWIDTH-1){1'b1}}, 1'b0}): (id_ex_pc + id_ex_imm); //calculates pc for jalr and branch inst
    assign f_pc = jump_branch ? redirect_pc : pc;
    assign jump_branch = ((id_ex_opcode == `B_TYPE) && e_brtaken) || (id_ex_opcode == `J_TYPE) || (id_ex_opcode == `I_TYPE_JALR);
    
    // stall and flush logic instantiation
    // For stage 1, you do not need to modify this
    stall_flush_logic stall_flush (
        .hazard_i(load_use_stall),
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
        .shamt_o(d_shamt),
        .imm_o(d_imm)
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
        .alusel_o(c_alusel)
    );

    //load-use detection, stalling logic
    logic d_uses_rs1, d_uses_rs2; //signals to indicate rs1 or rs2 usage
    // logic load_use_stall; //stall signal
    always_comb begin
      d_uses_rs1 = 1'b0;
      d_uses_rs2 = 1'b0;
      case (d_opcode)
        `R_TYPE: begin
            d_uses_rs1 = 1'b1;
            d_uses_rs2 = 1'b1;
        end
        `I_TYPE, `I_TYPE_L, `I_TYPE_JALR: d_uses_rs1 = 1'b1;
        `S_TYPE, `B_TYPE: begin
            d_uses_rs1 = 1'b1;
            d_uses_rs2 = 1'b1;
        end
        default: begin
            d_uses_rs1 = 1'b0;
            d_uses_rs2 = 1'b0;
        end
      endcase
    end

    assign load_use_stall = id_ex_memren && (id_ex_rd != 5'd0) && ((d_uses_rs1 && (id_ex_rd == d_rs1)) || (d_uses_rs2 && (id_ex_rd == d_rs2)));

    //ID/EX pipeline registers
    // logic [AWIDTH-1:0] id_ex_pc;
    logic [DWIDTH-1:0] id_ex_insn;
    logic [DWIDTH-1:0] id_ex_rs1data;
    logic [DWIDTH-1:0] id_ex_rs2data;
    // logic [6:0] id_ex_opcode;
    // logic [4:0] id_ex_rd;
    logic [4:0] id_ex_rs1;
    logic [4:0] id_ex_rs2;
    logic [6:0] id_ex_funct7;
    logic [2:0] id_ex_funct3;
    // logic [DWIDTH-1:0] id_ex_imm;
    logic [3:0] id_ex_alusel;
    logic id_ex_regwren;
    logic id_ex_rs1sel;
    logic id_ex_rs2sel;
    logic [1:0] id_ex_wbsel;
    // logic id_ex_memren;
    logic id_ex_memwren;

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
      end
    end

    // ---------- EXECUTE STAGE --------- //
    // execute signals
    logic [DWIDTH - 1:0] alu_A, alu_B, mux_B, e_res;
    // logic e_brtaken;

    // Logic hole 5 (LH5): Complete the logic to determine the inputs to the ALU
    //                     alu_A, mux_B, alu_B

    assign alu_A = id_ex_rs1sel ? id_ex_pc : ex_rs1_fwd;
    assign mux_B = id_ex_rs2sel ? ex_rs2_fwd : id_ex_imm;
    assign alu_B = mux_B;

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
    logic [AWIDTH-1:0] e_wb_pc;
    logic [DWIDTH-1:0] e_wb_insn;
    logic [DWIDTH-1:0] e_wb_res;
    logic [4:0] e_wb_rd;
    logic [1:0] e_wb_wbsel;
    logic e_wb_regwren;
    logic [DWIDTH-1:0] e_wb_store_data;
    logic [2:0] e_wb_funct3;
    logic e_wb_memren;
    logic e_wb_memwren;

    always_ff @(posedge clk) begin
      if (reset) begin
        e_wb_pc          <= '0;
        e_wb_insn        <= `NOP;
        e_wb_res         <= '0;
        e_wb_rd          <= '0;
        e_wb_wbsel       <= '0;
        e_wb_regwren     <= 1'b0;
        e_wb_store_data  <= '0;
        e_wb_funct3      <= '0;
        e_wb_memren      <= 1'b0;
        e_wb_memwren     <= 1'b0;
      end else begin
        e_wb_pc          <= id_ex_pc;
        e_wb_insn        <= id_ex_insn;
        e_wb_res         <= e_res;
        e_wb_rd          <= id_ex_rd;
        e_wb_wbsel       <= id_ex_wbsel;
        e_wb_regwren     <= id_ex_regwren;
        e_wb_store_data  <= ex_rs2_fwd;
        e_wb_funct3      <= id_ex_funct3;
        e_wb_memren      <= id_ex_memren;
        e_wb_memwren     <= id_ex_memwren;        
      end
    end
    
    // ---------- MEMORY STAGE ---------- //
    logic insn_en;
    logic [DWIDTH-1:0] m_data_o;
    logic [DWIDTH-1:0] mem_data;

    // Read instruction from memory only if no reset.
    assign insn_en = 1'b1;
    assign mem_data = e_wb_store_data;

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
        .addr_i(e_wb_res),
        .data_i(e_wb_store_data),
        .funct3_i(e_wb_funct3),
        .memren_i(e_wb_memren),
        .memwren_i(e_wb_memwren),
        .insnen_i(insn_en),
        .insn_o(f_insn),
        .data_o(m_data_o)
    );

    //forwarding logic
    assign e_wb_forward_value = (e_wb_wbsel  == `WB_PC4) ? e_wb_pc + 32'd4  : (e_wb_wbsel == `WB_MEM ? m_data_o : e_wb_res);

    always_comb begin
      ex_rs1_fwd = id_ex_rs1data;
      if(e_wb_regwren && (e_wb_rd != 0) && (e_wb_rd == id_ex_rs1))
        ex_rs1_fwd = e_wb_forward_value;
      else if (m_wb_regwren && (m_wb_rd != 0) && (m_wb_rd == id_ex_rs1))
        ex_rs1_fwd = wb_data;

      ex_rs2_fwd = id_ex_rs2data;
      if((id_ex_rs2sel || id_ex_memwren) && e_wb_regwren && (e_wb_rd != 0) && (e_wb_rd == id_ex_rs2))
        ex_rs2_fwd = e_wb_forward_value;
      else if ((id_ex_rs2sel || id_ex_memwren) && m_wb_regwren && (m_wb_rd != 0) && (m_wb_rd == id_ex_rs2))
        ex_rs2_fwd = wb_data;
    end
    
    //MEM/WB pipeline registers
    logic [AWIDTH-1:0] m_wb_pc;
    logic [DWIDTH-1:0] m_wb_res;
    // logic [4:0] m_wb_rd;
    logic [1:0] m_wb_wbsel;
    // logic m_wb_regwren;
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
        m_wb_pc          <= e_wb_pc;
        m_wb_res         <= e_wb_res;
        m_wb_rd          <= e_wb_rd;
        m_wb_wbsel       <= e_wb_wbsel;
        m_wb_regwren     <= e_wb_regwren;
        m_wb_memren      <= e_wb_memren;
        m_wb_memwren     <= e_wb_memwren;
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
    // logic [DWIDTH - 1:0] r_rs1data, r_rs2data;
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
