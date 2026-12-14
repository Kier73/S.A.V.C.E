`timescale 1ns/1ps
// Synthesizable Verilog-2005 RTL: Single-Cycle I* (2I) Holonomy Engine + Trap Detector
// Exact integer Z[phi]/2 quaternion multiplier (zero floating-point)

module istar_decode (
    input  wire [6:0]  idx_in,
    output reg  [23:0] q_out
);
    always @(*) begin
        case (idx_in)
            7'd0: q_out = 24'h400000;
            7'd1: q_out = 24'hc00000;
            7'd2: q_out = 24'h010000;
            7'd3: q_out = 24'h030000;
            7'd4: q_out = 24'h000400;
            7'd5: q_out = 24'h000c00;
            7'd6: q_out = 24'h000010;
            7'd7: q_out = 24'h000030;
            7'd8: q_out = 24'h208208;
            7'd9: q_out = 24'h208238;
            7'd10: q_out = 24'h208e08;
            7'd11: q_out = 24'h208e38;
            7'd12: q_out = 24'h238208;
            7'd13: q_out = 24'h238238;
            7'd14: q_out = 24'h238e08;
            7'd15: q_out = 24'h238e38;
            7'd16: q_out = 24'he08208;
            7'd17: q_out = 24'he08238;
            7'd18: q_out = 24'he08e08;
            7'd19: q_out = 24'he08e38;
            7'd20: q_out = 24'he38208;
            7'd21: q_out = 24'he38238;
            7'd22: q_out = 24'he38e08;
            7'd23: q_out = 24'he38e38;
            7'd24: q_out = 24'h008079;
            7'd25: q_out = 24'h00804f;
            7'd26: q_out = 24'h0081f9;
            7'd27: q_out = 24'h0081cf;
            7'd28: q_out = 24'h038079;
            7'd29: q_out = 24'h03804f;
            7'd30: q_out = 24'h0381f9;
            7'd31: q_out = 24'h0381cf;
            7'd32: q_out = 24'h039201;
            7'd33: q_out = 24'h00f201;
            7'd34: q_out = 24'h039207;
            7'd35: q_out = 24'h00f207;
            7'd36: q_out = 24'h039e01;
            7'd37: q_out = 24'h00fe01;
            7'd38: q_out = 24'h039e07;
            7'd39: q_out = 24'h00fe07;
            7'd40: q_out = 24'h001e48;
            7'd41: q_out = 24'h0013c8;
            7'd42: q_out = 24'h007e48;
            7'd43: q_out = 24'h0073c8;
            7'd44: q_out = 24'h001e78;
            7'd45: q_out = 24'h0013f8;
            7'd46: q_out = 24'h007e78;
            7'd47: q_out = 24'h0073f8;
            7'd48: q_out = 24'h200e41;
            7'd49: q_out = 24'h2003c1;
            7'd50: q_out = 24'h200e47;
            7'd51: q_out = 24'h2003c7;
            7'd52: q_out = 24'he00e41;
            7'd53: q_out = 24'he003c1;
            7'd54: q_out = 24'he00e47;
            7'd55: q_out = 24'he003c7;
            7'd56: q_out = 24'h040239;
            7'd57: q_out = 24'h04020f;
            7'd58: q_out = 24'h1c0239;
            7'd59: q_out = 24'h1c020f;
            7'd60: q_out = 24'h040e39;
            7'd61: q_out = 24'h040e0f;
            7'd62: q_out = 24'h1c0e39;
            7'd63: q_out = 24'h1c0e0f;
            7'd64: q_out = 24'he40048;
            7'd65: q_out = 24'h3c0048;
            7'd66: q_out = 24'he401c8;
            7'd67: q_out = 24'h3c01c8;
            7'd68: q_out = 24'he40078;
            7'd69: q_out = 24'h3c0078;
            7'd70: q_out = 24'he401f8;
            7'd71: q_out = 24'h3c01f8;
            7'd72: q_out = 24'h201039;
            7'd73: q_out = 24'h20100f;
            7'd74: q_out = 24'h207039;
            7'd75: q_out = 24'h20700f;
            7'd76: q_out = 24'he01039;
            7'd77: q_out = 24'he0100f;
            7'd78: q_out = 24'he07039;
            7'd79: q_out = 24'he0700f;
            7'd80: q_out = 24'he48001;
            7'd81: q_out = 24'h3c8001;
            7'd82: q_out = 24'he48007;
            7'd83: q_out = 24'h3c8007;
            7'd84: q_out = 24'he78001;
            7'd85: q_out = 24'h3f8001;
            7'd86: q_out = 24'he78007;
            7'd87: q_out = 24'h3f8007;
            7'd88: q_out = 24'h079008;
            7'd89: q_out = 24'h04f008;
            7'd90: q_out = 24'h1f9008;
            7'd91: q_out = 24'h1cf008;
            7'd92: q_out = 24'h079038;
            7'd93: q_out = 24'h04f038;
            7'd94: q_out = 24'h1f9038;
            7'd95: q_out = 24'h1cf038;
            7'd96: q_out = 24'h239040;
            7'd97: q_out = 24'h20f040;
            7'd98: q_out = 24'h2391c0;
            7'd99: q_out = 24'h20f1c0;
            7'd100: q_out = 24'he39040;
            7'd101: q_out = 24'he0f040;
            7'd102: q_out = 24'he391c0;
            7'd103: q_out = 24'he0f1c0;
            7'd104: q_out = 24'h048e40;
            7'd105: q_out = 24'h0483c0;
            7'd106: q_out = 24'h1c8e40;
            7'd107: q_out = 24'h1c83c0;
            7'd108: q_out = 24'h078e40;
            7'd109: q_out = 24'h0783c0;
            7'd110: q_out = 24'h1f8e40;
            7'd111: q_out = 24'h1f83c0;
            7'd112: q_out = 24'he41200;
            7'd113: q_out = 24'h3c1200;
            7'd114: q_out = 24'he47200;
            7'd115: q_out = 24'h3c7200;
            7'd116: q_out = 24'he41e00;
            7'd117: q_out = 24'h3c1e00;
            7'd118: q_out = 24'he47e00;
            7'd119: q_out = 24'h3c7e00;
            default: q_out = 24'h400000; // identity (+1)
        endcase
    end
endmodule

module istar_encode (
    input  wire [23:0] q_in,
    output reg  [6:0]  idx_out
);
    always @(*) begin
        case (q_in)
            24'h400000: idx_out = 7'd0;
            24'hc00000: idx_out = 7'd1;
            24'h010000: idx_out = 7'd2;
            24'h030000: idx_out = 7'd3;
            24'h000400: idx_out = 7'd4;
            24'h000c00: idx_out = 7'd5;
            24'h000010: idx_out = 7'd6;
            24'h000030: idx_out = 7'd7;
            24'h208208: idx_out = 7'd8;
            24'h208238: idx_out = 7'd9;
            24'h208e08: idx_out = 7'd10;
            24'h208e38: idx_out = 7'd11;
            24'h238208: idx_out = 7'd12;
            24'h238238: idx_out = 7'd13;
            24'h238e08: idx_out = 7'd14;
            24'h238e38: idx_out = 7'd15;
            24'he08208: idx_out = 7'd16;
            24'he08238: idx_out = 7'd17;
            24'he08e08: idx_out = 7'd18;
            24'he08e38: idx_out = 7'd19;
            24'he38208: idx_out = 7'd20;
            24'he38238: idx_out = 7'd21;
            24'he38e08: idx_out = 7'd22;
            24'he38e38: idx_out = 7'd23;
            24'h008079: idx_out = 7'd24;
            24'h00804f: idx_out = 7'd25;
            24'h0081f9: idx_out = 7'd26;
            24'h0081cf: idx_out = 7'd27;
            24'h038079: idx_out = 7'd28;
            24'h03804f: idx_out = 7'd29;
            24'h0381f9: idx_out = 7'd30;
            24'h0381cf: idx_out = 7'd31;
            24'h039201: idx_out = 7'd32;
            24'h00f201: idx_out = 7'd33;
            24'h039207: idx_out = 7'd34;
            24'h00f207: idx_out = 7'd35;
            24'h039e01: idx_out = 7'd36;
            24'h00fe01: idx_out = 7'd37;
            24'h039e07: idx_out = 7'd38;
            24'h00fe07: idx_out = 7'd39;
            24'h001e48: idx_out = 7'd40;
            24'h0013c8: idx_out = 7'd41;
            24'h007e48: idx_out = 7'd42;
            24'h0073c8: idx_out = 7'd43;
            24'h001e78: idx_out = 7'd44;
            24'h0013f8: idx_out = 7'd45;
            24'h007e78: idx_out = 7'd46;
            24'h0073f8: idx_out = 7'd47;
            24'h200e41: idx_out = 7'd48;
            24'h2003c1: idx_out = 7'd49;
            24'h200e47: idx_out = 7'd50;
            24'h2003c7: idx_out = 7'd51;
            24'he00e41: idx_out = 7'd52;
            24'he003c1: idx_out = 7'd53;
            24'he00e47: idx_out = 7'd54;
            24'he003c7: idx_out = 7'd55;
            24'h040239: idx_out = 7'd56;
            24'h04020f: idx_out = 7'd57;
            24'h1c0239: idx_out = 7'd58;
            24'h1c020f: idx_out = 7'd59;
            24'h040e39: idx_out = 7'd60;
            24'h040e0f: idx_out = 7'd61;
            24'h1c0e39: idx_out = 7'd62;
            24'h1c0e0f: idx_out = 7'd63;
            24'he40048: idx_out = 7'd64;
            24'h3c0048: idx_out = 7'd65;
            24'he401c8: idx_out = 7'd66;
            24'h3c01c8: idx_out = 7'd67;
            24'he40078: idx_out = 7'd68;
            24'h3c0078: idx_out = 7'd69;
            24'he401f8: idx_out = 7'd70;
            24'h3c01f8: idx_out = 7'd71;
            24'h201039: idx_out = 7'd72;
            24'h20100f: idx_out = 7'd73;
            24'h207039: idx_out = 7'd74;
            24'h20700f: idx_out = 7'd75;
            24'he01039: idx_out = 7'd76;
            24'he0100f: idx_out = 7'd77;
            24'he07039: idx_out = 7'd78;
            24'he0700f: idx_out = 7'd79;
            24'he48001: idx_out = 7'd80;
            24'h3c8001: idx_out = 7'd81;
            24'he48007: idx_out = 7'd82;
            24'h3c8007: idx_out = 7'd83;
            24'he78001: idx_out = 7'd84;
            24'h3f8001: idx_out = 7'd85;
            24'he78007: idx_out = 7'd86;
            24'h3f8007: idx_out = 7'd87;
            24'h079008: idx_out = 7'd88;
            24'h04f008: idx_out = 7'd89;
            24'h1f9008: idx_out = 7'd90;
            24'h1cf008: idx_out = 7'd91;
            24'h079038: idx_out = 7'd92;
            24'h04f038: idx_out = 7'd93;
            24'h1f9038: idx_out = 7'd94;
            24'h1cf038: idx_out = 7'd95;
            24'h239040: idx_out = 7'd96;
            24'h20f040: idx_out = 7'd97;
            24'h2391c0: idx_out = 7'd98;
            24'h20f1c0: idx_out = 7'd99;
            24'he39040: idx_out = 7'd100;
            24'he0f040: idx_out = 7'd101;
            24'he391c0: idx_out = 7'd102;
            24'he0f1c0: idx_out = 7'd103;
            24'h048e40: idx_out = 7'd104;
            24'h0483c0: idx_out = 7'd105;
            24'h1c8e40: idx_out = 7'd106;
            24'h1c83c0: idx_out = 7'd107;
            24'h078e40: idx_out = 7'd108;
            24'h0783c0: idx_out = 7'd109;
            24'h1f8e40: idx_out = 7'd110;
            24'h1f83c0: idx_out = 7'd111;
            24'he41200: idx_out = 7'd112;
            24'h3c1200: idx_out = 7'd113;
            24'he47200: idx_out = 7'd114;
            24'h3c7200: idx_out = 7'd115;
            24'he41e00: idx_out = 7'd116;
            24'h3c1e00: idx_out = 7'd117;
            24'he47e00: idx_out = 7'd118;
            24'h3c7e00: idx_out = 7'd119;
            default: idx_out = 7'd0;
        endcase
    end
endmodule

module istar_mul_comb (
    input  wire [6:0] a_idx,
    input  wire [6:0] b_idx,
    output wire [6:0] prod_idx
);
    wire [23:0] qa, qb;
    istar_decode u_dec_a (.idx_in(a_idx), .q_out(qa));
    istar_decode u_dec_b (.idx_in(b_idx), .q_out(qb));

    wire signed [2:0] w1a = qa[23:21], w1b = qa[20:18];
    wire signed [2:0] x1a = qa[17:15], x1b = qa[14:12];
    wire signed [2:0] y1a = qa[11:9],  y1b = qa[8:6];
    wire signed [2:0] z1a = qa[5:3],   z1b = qa[2:0];

    wire signed [2:0] w2a = qb[23:21], w2b = qb[20:18];
    wire signed [2:0] x2a = qb[17:15], x2b = qb[14:12];
    wire signed [2:0] y2a = qb[11:9],  y2b = qb[8:6];
    wire signed [2:0] z2a = qb[5:3],   z2b = qb[2:0];

    // Z[phi] products: (a + b*phi)(c + d*phi) = (ac + bd) + (ad + bc + bd)*phi
    // Each term is signed 6-bit; sum of 4 terms fits in signed 7-bit; /2 fits in signed 3-bit.
    function signed [6:0] zphi_a;
        input signed [2:0] a, b, c, d;
        begin
            zphi_a = (a * c) + (b * d);
        end
    endfunction

    function signed [6:0] zphi_b;
        input signed [2:0] a, b, c, d;
        begin
            zphi_b = (a * d) + (b * c) + (b * d);
        end
    endfunction

    wire signed [6:0] wa_sum = zphi_a(w1a,w1b,w2a,w2b) - zphi_a(x1a,x1b,x2a,x2b)
                             - zphi_a(y1a,y1b,y2a,y2b) - zphi_a(z1a,z1b,z2a,z2b);
    wire signed [6:0] wb_sum = zphi_b(w1a,w1b,w2a,w2b) - zphi_b(x1a,x1b,x2a,x2b)
                             - zphi_b(y1a,y1b,y2a,y2b) - zphi_b(z1a,z1b,z2a,z2b);

    wire signed [6:0] xa_sum = zphi_a(w1a,w1b,x2a,x2b) + zphi_a(x1a,x1b,w2a,w2b)
                             + zphi_a(y1a,y1b,z2a,z2b) - zphi_a(z1a,z1b,y2a,y2b);
    wire signed [6:0] xb_sum = zphi_b(w1a,w1b,x2a,x2b) + zphi_b(x1a,x1b,w2a,w2b)
                             + zphi_b(y1a,y1b,z2a,z2b) - zphi_b(z1a,z1b,y2a,y2b);

    wire signed [6:0] ya_sum = zphi_a(w1a,w1b,y2a,y2b) - zphi_a(x1a,x1b,z2a,z2b)
                             + zphi_a(y1a,y1b,w2a,w2b) + zphi_a(z1a,z1b,x2a,x2b);
    wire signed [6:0] yb_sum = zphi_b(w1a,w1b,y2a,y2b) - zphi_b(x1a,x1b,z2a,z2b)
                             + zphi_b(y1a,y1b,w2a,w2b) + zphi_b(z1a,z1b,x2a,x2b);

    wire signed [6:0] za_sum = zphi_a(w1a,w1b,z2a,z2b) + zphi_a(x1a,x1b,y2a,y2b)
                             - zphi_a(y1a,y1b,x2a,x2b) + zphi_a(z1a,z1b,w2a,w2b);
    wire signed [6:0] zb_sum = zphi_b(w1a,w1b,z2a,z2b) + zphi_b(x1a,x1b,y2a,y2b)
                             - zphi_b(y1a,y1b,x2a,x2b) + zphi_b(z1a,z1b,w2a,w2b);

    // Exact division by 2 via bit slice [3:1] (all sums are guaranteed even in 2I)
    wire [23:0] q_prod = {
        wa_sum[3:1], wb_sum[3:1],
        xa_sum[3:1], xb_sum[3:1],
        ya_sum[3:1], yb_sum[3:1],
        za_sum[3:1], zb_sum[3:1]
    };

    istar_encode u_enc (.q_in(q_prod), .idx_out(prod_idx));
endmodule

module istar_holonomy (
    input  wire       clk,
    input  wire       rst_n,
    input  wire       clear_state,
    input  wire       en,
    input  wire [6:0] elem_in,
    input  wire       check_en,
    input  wire [6:0] expected_holonomy,
    output reg  [6:0] holonomy_out,
    output reg        trap_out
);
    wire [6:0] base_state = clear_state ? 7'd0 : holonomy_out;
    wire [6:0] next_holonomy;

    istar_mul_comb u_mul (
        .a_idx(base_state),
        .b_idx(elem_in),
        .prod_idx(next_holonomy)
    );

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            holonomy_out <= 7'd0;
            trap_out     <= 1'b0;
        end else if (en) begin
            holonomy_out <= next_holonomy;
            if (check_en && (next_holonomy != expected_holonomy)) begin
                trap_out <= 1'b1;
            end else begin
                trap_out <= 1'b0;
            end
        end
    end
endmodule
