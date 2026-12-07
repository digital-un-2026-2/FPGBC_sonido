#include <gb/gb.h>
#include "sonidos.h"

static volatile uint8_t * const WAVE_RAM = (volatile uint8_t *)0xFF30;

static const uint8_t onda_triangular[16] = {
    0x01, 0x23, 0x45, 0x67, 0x89, 0xAB, 0xCD, 0xEF,
    0xFE, 0xDC, 0xBA, 0x98, 0x76, 0x54, 0x32, 0x10
};

static uint8_t sfx_activo = TOTAL_SFX;
static uint8_t sfx_paso   = 0;
static uint8_t sfx_timer  = 0;

static void tocar_nota_ch2(uint8_t duty, uint8_t env, uint8_t freq_lo, uint8_t freq_hi) {
    NR21_REG = duty;
    NR22_REG = env;
    NR23_REG = freq_lo;
    NR24_REG = (uint8_t)(0x80 | (freq_hi & 0x07));
}

void sonidos_init(void) {
    uint8_t i;
    NR52_REG = 0x80;
    NR50_REG = 0x77;
    NR51_REG = 0xFF;

    NR30_REG = 0x00;
    for (i = 0; i < 16; i++) {
        WAVE_RAM[i] = onda_triangular[i];
    }

    sfx_activo = TOTAL_SFX;
    sfx_paso   = 0;
    sfx_timer  = 0;
}

void sonidos_stop(void) {
    NR12_REG = 0x00; NR14_REG = 0x80;
    NR22_REG = 0x00; NR24_REG = 0x80;
    NR30_REG = 0x00;
    NR42_REG = 0x00; NR44_REG = 0x80;
    sfx_activo = TOTAL_SFX;
    sfx_paso   = 0;
    sfx_timer  = 0;
}

void sonidos_play(SonidoID id) {
    sfx_activo = TOTAL_SFX;
    sfx_paso   = 0;
    sfx_timer  = 0;

    switch (id) {
        case SFX_CURSOR:
            tocar_nota_ch2(0x80, 0xB1, 0x73, 0x07);
            break;
        case SFX_SELECCIONAR:
            tocar_nota_ch2(0x80, 0xE2, 0x0B, 0x06);
            sfx_activo = SFX_SELECCIONAR;
            sfx_paso   = 1;
            sfx_timer  = 4;
            break;
        case SFX_ATRAS:
            tocar_nota_ch2(0x80, 0xE2, 0x53, 0x06);
            sfx_activo = SFX_ATRAS;
            sfx_paso   = 1;
            sfx_timer  = 4;
            break;
        case SFX_SALTO:
            NR10_REG = 0x15;
            NR11_REG = 0x80;
            NR12_REG = 0xF3;
            NR13_REG = 0x00;
            NR14_REG = 0x85;
            break;
        case SFX_DISPARO:
            NR10_REG = 0x1D;
            NR11_REG = 0x40;
            NR12_REG = 0xF2;
            NR13_REG = 0x80;
            NR14_REG = 0x87;
            break;
        case SFX_MONEDA:
            tocar_nota_ch2(0x80, 0xF2, 0x06, 0x07);
            sfx_activo = SFX_MONEDA;
            sfx_paso   = 1;
            sfx_timer  = 4;
            break;
        case SFX_POWERUP:
            tocar_nota_ch2(0x80, 0xE2, 0x0B, 0x06);
            sfx_activo = SFX_POWERUP;
            sfx_paso   = 1;
            sfx_timer  = 4;
            break;
        case SFX_GOLPE:
            NR41_REG = 0x00;
            NR42_REG = 0xF2;
            NR43_REG = 0x3D;
            NR44_REG = 0x80;
            break;
        case SFX_EXPLOSION:
            NR41_REG = 0x00;
            NR42_REG = 0xF5;
            NR43_REG = 0x57;
            NR44_REG = 0x80;
            break;
        case SFX_PASO:
            NR41_REG = 0x00;
            NR42_REG = 0x91;
            NR43_REG = 0x44;
            NR44_REG = 0x80;
            break;
        case SFX_CHOQUE:
            NR30_REG = 0x80;
            NR31_REG = 0xD8;
            NR32_REG = 0x20;
            NR33_REG = 0x20;
            NR34_REG = 0xC0;
            break;
        case SFX_VICTORIA:
            tocar_nota_ch2(0x80, 0xE3, 0x0B, 0x06);
            sfx_activo = SFX_VICTORIA;
            sfx_paso   = 1;
            sfx_timer  = 7;
            break;
        default:
            break;
    }
}

void sonidos_update(void) {
    if (sfx_activo >= TOTAL_SFX) return;
    if (sfx_timer > 0) {
        sfx_timer--;
        return;
    }
    switch (sfx_activo) {
        case SFX_SELECCIONAR:
            tocar_nota_ch2(0x80, 0xE3, 0x73, 0x06);
            sfx_activo = TOTAL_SFX;
            break;
        case SFX_ATRAS:
            tocar_nota_ch2(0x80, 0xE3, 0xD6, 0x05);
            sfx_activo = TOTAL_SFX;
            break;
        case SFX_MONEDA:
            tocar_nota_ch2(0x80, 0xF4, 0x53, 0x07);
            sfx_activo = TOTAL_SFX;
            break;
        case SFX_POWERUP:
            if (sfx_paso == 1) {
                tocar_nota_ch2(0x80, 0xE2, 0x53, 0x06);
                sfx_paso = 2; sfx_timer = 4;
            } else if (sfx_paso == 2) {
                tocar_nota_ch2(0x80, 0xE2, 0x73, 0x06);
                sfx_paso = 3; sfx_timer = 4;
            } else {
                tocar_nota_ch2(0x80, 0xF4, 0x0B, 0x07);
                sfx_activo = TOTAL_SFX;
            }
            break;
        case SFX_VICTORIA:
            if (sfx_paso == 1) {
                tocar_nota_ch2(0x80, 0xE3, 0x53, 0x06);
                sfx_paso = 2; sfx_timer = 7;
            } else if (sfx_paso == 2) {
                tocar_nota_ch2(0x80, 0xE3, 0x73, 0x06);
                sfx_paso = 3; sfx_timer = 7;
            } else {
                tocar_nota_ch2(0x80, 0xF5, 0x0B, 0x07);
                sfx_activo = TOTAL_SFX;
            }
            break;
        default:
            sfx_activo = TOTAL_SFX;
            break;
    }
}
