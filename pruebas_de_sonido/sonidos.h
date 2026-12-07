#ifndef SONIDOS_H
#define SONIDOS_H

#include <stdint.h>

typedef enum {
    SFX_CURSOR = 0,
    SFX_SELECCIONAR,
    SFX_ATRAS,
    SFX_SALTO,
    SFX_DISPARO,
    SFX_MONEDA,
    SFX_POWERUP,
    SFX_GOLPE,
    SFX_EXPLOSION,
    SFX_PASO,
    SFX_CHOQUE,
    SFX_VICTORIA,
    TOTAL_SFX
} SonidoID;

void sonidos_init(void);
void sonidos_play(SonidoID id);
void sonidos_update(void);
void sonidos_stop(void);

#endif
