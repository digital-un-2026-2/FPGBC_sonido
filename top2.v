module top #(
    parameter CLK_HZ = 25_000_000
)(
    input  clk,
    input  rst_n,    // pin 120 (boton central)
    input  vol_up,   // pin 119 (subir)
    input  vol_down, // pin 121 (bajar)
    output audio_l,  // pin 56
    output audio_r,  // pin 57
    output amp_sd    // pin 58 -> SHUTDOWN TC8002D (0 = activo)
);
    localparam HALF       = CLK_HZ / (1000 * 2); // Tono 1 kHz
    localparam DB_CYCLES  = 500_000;             // Antirrebote 20 ms a 25 MHz

    reg [31:0] cnt     = 0;
    reg        tone    = 0;
    reg [7:0]  pwm_cnt = 0;

    reg [18:0] db_cnt   = 0;
    reg        up_prev  = 1'b1;
    reg        dn_prev  = 1'b1;
    reg [3:0]  vol_idx  = 4'd5; // Nivel inicial medio (0..8)
    reg [7:0]  duty     = 8'd64;

    // Generador de onda de 1 kHz y portadora PWM de 97.6 kHz
    always @(posedge clk) begin
        pwm_cnt <= pwm_cnt + 8'd1;
        if (cnt >= HALF - 1) begin
            cnt  <= 0;
            tone <= ~tone;
        end else begin
            cnt <= cnt + 1;
        end
    end

    // Lectura de rueda (activa en bajo) cada 20 ms
    always @(posedge clk) begin
        if (db_cnt >= DB_CYCLES - 1) begin
            db_cnt <= 0;
            if (up_prev && !vol_up && (vol_idx < 4'd8))
                vol_idx <= vol_idx + 4'd1;
            else if (dn_prev && !vol_down && (vol_idx > 4'd0))
                vol_idx <= vol_idx - 4'd1;
            up_prev <= vol_up;
            dn_prev <= vol_down;
        end else begin
            db_cnt <= db_cnt + 1;
        end
    end

    // Curva logaritmica de ciclo util para percepcion auditiva natural
    always @(*) begin
        case (vol_idx)
            4'd0: duty = 8'd0;   // Silencio
            4'd1: duty = 8'd4;
            4'd2: duty = 8'd8;
            4'd3: duty = 8'd16;
            4'd4: duty = 8'd32;
            4'd5: duty = 8'd64;
            4'd6: duty = 8'd128;
            4'd7: duty = 8'd192;
            default: duty = 8'd255; // Maximo
        endcase
    end

    wire audio_pwm = tone && (pwm_cnt < duty);

    assign audio_l = audio_pwm;
    assign audio_r = audio_pwm;
    assign amp_sd  = 1'b0;
endmodule