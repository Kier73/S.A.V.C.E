`timescale 1ns/1ps

module tb_istar_holonomy;
    reg        clk;
    reg        rst_n;
    reg        clear_state;
    reg        en;
    reg  [6:0] elem_in;
    reg        check_en;
    reg  [6:0] expected_holonomy;
    wire [6:0] holonomy_out;
    wire       trap_out;

    istar_holonomy dut (
        .clk(clk),
        .rst_n(rst_n),
        .clear_state(clear_state),
        .en(en),
        .elem_in(elem_in),
        .check_en(check_en),
        .expected_holonomy(expected_holonomy),
        .holonomy_out(holonomy_out),
        .trap_out(trap_out)
    );

    reg [39:0] vectors [0:255];
    integer i;
    integer passed;
    integer failed;
    integer traps_seen;

    reg [7:0] v_reset;
    reg [7:0] v_elem;
    reg [7:0] v_exp_h;
    reg [7:0] v_ref_h;
    reg [7:0] v_ctrl;

    always #5 clk = ~clk;

    initial begin
        clk = 1'b0;
        rst_n = 1'b0;
        clear_state = 1'b0;
        en = 1'b0;
        elem_in = 7'd0;
        check_en = 1'b0;
        expected_holonomy = 7'd0;
        passed = 0;
        failed = 0;
        traps_seen = 0;

        $readmemh("/tmp/savce_v2_build/m5_swarm_gatekeeper/rtl_vectors.hex", vectors);

        #12;
        rst_n = 1'b1;

        for (i = 0; i < 256; i = i + 1) begin
            v_reset = vectors[i][39:32];
            v_elem  = vectors[i][31:24];
            v_exp_h = vectors[i][23:16];
            v_ref_h = vectors[i][15:8];
            v_ctrl  = vectors[i][7:0];

            @(negedge clk);
            clear_state       = v_reset[0];
            elem_in           = v_elem[6:0];
            expected_holonomy = v_exp_h[6:0];
            check_en          = v_ctrl[1];
            en                = 1'b1;

            @(posedge clk);
            #1;
            if ((holonomy_out === v_ref_h[6:0]) && (trap_out === v_ctrl[0])) begin
                passed = passed + 1;
                if (trap_out) traps_seen = traps_seen + 1;
            end else begin
                $display("MISMATCH vec=%0d: got h=%0d trap=%0d, expected h=%0d trap=%0d",
                         i, holonomy_out, trap_out, v_ref_h[6:0], v_ctrl[0]);
                failed = failed + 1;
            end
        end

        @(negedge clk);
        en = 1'b0;

        $display("RTL_SIM_RESULT passed=%0d failed=%0d total=256 traps_verified=%0d",
                 passed, failed, traps_seen);
        if (failed != 0) begin
            $display("RTL_PARITY_FAIL");
            $finish_and_return(1);
        end else begin
            $display("RTL_PARITY_PASS");
            $finish;
        end
    end
endmodule
