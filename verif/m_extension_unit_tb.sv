`include "../code/constants.svh"

`timescale 1ns/1ps

module m_extension_unit_tb;
    localparam int DWIDTH = 32;

    logic clk = 1'b0;
    logic rst = 1'b1;
    logic start_i = 1'b0;
    logic [6:0] opcode_i = `R_TYPE;
    logic [6:0] funct7_i = `F7_M;
    logic [2:0] funct3_i = '0;
    logic [DWIDTH-1:0] rs1_i = '0;
    logic [DWIDTH-1:0] rs2_i = '0;
    logic busy_o;
    logic done_o;
    logic [DWIDTH-1:0] res_o;

    always #5 clk = ~clk;

    m_extension_unit #(
        .DWIDTH(DWIDTH)
    ) dut (
        .clk(clk),
        .rst(rst),
        .start_i(start_i),
        .opcode_i(opcode_i),
        .funct7_i(funct7_i),
        .funct3_i(funct3_i),
        .rs1_i(rs1_i),
        .rs2_i(rs2_i),
        .busy_o(busy_o),
        .done_o(done_o),
        .res_o(res_o)
    );

    task automatic check_div( 
        input logic [2:0] operation, //funct3 for division operation
        input logic [DWIDTH-1:0] operand_a,
        input logic [DWIDTH-1:0] operand_b,
        input logic [DWIDTH-1:0] expected_quotient,
        input logic [DWIDTH-1:0] expected_remainder,
        input string test_name
    );
        int cycles;
        begin
            @(negedge clk);
            funct3_i = operation;
            rs1_i = operand_a;
            rs2_i = operand_b;
            start_i = 1'b1;

            @(posedge clk);
            #1;
            start_i = 1'b0;
            if (!busy_o)
                $fatal(1, "%s: unit did not assert busy after start", test_name);

            cycles = 0;
            while (!done_o && cycles < DWIDTH + 1) begin
                @(posedge clk);
                #1;
                cycles++;
            end

            if (!done_o)
                $fatal(1, "%s: timed out waiting for done", test_name);
            if (busy_o)
                $fatal(1, "%s: busy remained high after completion", test_name);
            if (res_o !== expected_quotient)
                $fatal(1, "%s: expected quotient %08h, got %08h",
                       test_name, expected_quotient, res_o);
            if (cycles != DWIDTH)
                $fatal(1, "%s: expected %0d processing cycles, got %0d",
                       test_name, DWIDTH, cycles);

            $display("PASS %s: quotient=%08h remainder=%08h cycles=%0d",
                     test_name, res_o, dut.remainder_q, cycles);
        end
    endtask

    task automatic check_mul(
        input logic [2:0] operation, //funct3 for multiplication operation
        input logic [DWIDTH-1:0] operand_a,
        input logic [DWIDTH-1:0] operand_b,
        input logic [DWIDTH-1:0] expected,
        input string test_name
    );
        int cycles;
        begin
            @(negedge clk);
            funct3_i = operation;
            rs1_i = operand_a;
            rs2_i = operand_b;
            start_i = 1'b1;

            @(posedge clk);
            #1;
            start_i = 1'b0;
            if (!busy_o)
                $fatal(1, "%s: unit did not assert busy after start", test_name);

            cycles = 0;
            while (!done_o && cycles < DWIDTH + 1) begin
                @(posedge clk);
                #1;
                cycles++;
            end

            if (!done_o)
                $fatal(1, "%s: timed out waiting for done", test_name);
            if (busy_o)
                $fatal(1, "%s: busy remained high after completion", test_name);
            if (res_o !== expected)
                $fatal(1, "%s: expected %08h, got %08h",
                       test_name, expected, res_o);
            if (cycles != DWIDTH)
                $fatal(1, "%s: expected %0d processing cycles, got %0d",
                       test_name, DWIDTH, cycles);

            $display("PASS %s: result=%08h cycles=%0d",
                     test_name, res_o, cycles);
        end
    endtask

    initial begin
        repeat (2) @(posedge clk);
        #1 rst = 1'b0;

        /* multiplication tests */
        //multiply by 0 or 1
        check_mul(3'b000, 32'd13, 32'd0, 32'd0,  "MUL 13*0");
        check_mul(3'b000, 32'd0,  32'd13, 32'd0,  "MUL 0*13");
        check_mul(3'b000, 32'd1,  32'd13, 32'd13, "MUL 1*13");
        check_mul(3'b000, 32'd13, 32'd1,  32'd13, "MUL 13*1");
        check_mul(3'b000, 32'hFFFF_FFFF, 32'd2, 32'hFFFF_FFFE,
                  "MUL 4294967295*2");

        // Signed high-half multiplication.
        check_mul(3'b001, 32'hFFFF_FFFF, 32'hFFFF_FFFF, 32'd0,
                  "MULH -1*-1");
        check_mul(3'b001, 32'h8000_0000, 32'd2, 32'hFFFF_FFFF,
                  "MULH -2147483648*2");
        check_mul(3'b001, 32'h7FFF_FFFF, 32'h7FFF_FFFF, 32'h3FFF_FFFF,
                  "MULH 2147483647*2147483647");

        // Signed-by-unsigned high-half multiplication.
        check_mul(3'b010, 32'hFFFF_FFFF, 32'hFFFF_FFFF, 32'hFFFF_FFFF,
                  "MULHSU -1*4294967295");
        check_mul(3'b010, 32'h8000_0000, 32'hFFFF_FFFF, 32'h8000_0000,
                  "MULHSU -2147483648*4294967295");

        // Unsigned high-half multiplication.
        check_mul(3'b011, 32'hFFFF_FFFF, 32'hFFFF_FFFF, 32'hFFFF_FFFE,
                  "MULHU 4294967295*4294967295");
        check_mul(3'b011, 32'h8000_0000, 32'd2, 32'd1,
                  "MULHU 2147483648*2");
        
        /* division tests */
        //divide by 0 or 1
        check_div(3'b100, 32'd13, 32'd0, 32'hFFFF_FFFF, 32'd13, "DIV 13/0");
        check_div(3'b100, 32'd0,  32'd13, 32'd0, 32'd0,  "DIV 0/13");
        check_div(3'b100, 32'd13, 32'd1, 32'd13, 32'd0,  "DIV 13/1");
        check_div(3'b100, 32'd1, 32'd13, 32'd0, 32'd1,  "DIV 1/13");
        //
        check_div(3'b101, 32'd20, 32'd3, 32'd6, 32'd2, "DIVU 20/3");
        check_div(3'b100, -32'sd20, 32'sd3, -32'sd6, -32'sd2, "DIV -20/3");
        //overflow cases
        check_div(3'b100, 32'h8000_0000, 32'hFFFF_FFFF,
          32'h8000_0000, 32'd0, "DIV -2147483648/-1");
        check_div(3'b110, 32'h8000_0000, 32'hFFFF_FFFF,
          32'h0000_0000, 32'd0, "REM -2147483648/-1");


        $display("All multiplication and division tests passed.");
        $finish;
    end
endmodule
