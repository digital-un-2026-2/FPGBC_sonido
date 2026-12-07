# Pruebas de Sonido — Biblioteca APU (FPGBC)

Biblioteca modular en C (`sonidos.h` y `sonidos.c`) junto con un menú interactivo de prueba (`main.c`) que ejercita los **4 canales independientes de la APU** (*Audio Processing Unit*).

## ¿Por qué se divide el audio en 4 canales?

* **Polifonía en tiempo real:** Permite reproducir melodía, acompañamiento grave y efectos de acción al mismo tiempo sin que un sonido corte a otro.
* **Bajo consumo de recursos:** En lugar de almacenar archivos de audio pesados en memoria, la CPU escribe una sola vez en registros de control (`NR10`–`NR52`) y cada generador sintetiza su onda por hardware.
* **Mezcla estéreo:** Mediante el registro `NR51`, cada canal puede enrutarse hacia la salida izquierda, derecha o ambas.

---

## Distribución de sonidos por canal

| Canal | Tipo de síntesis | Función en el audio | Efectos incluidos en `sonidos.c` |
| :--- | :--- | :--- | :--- |
| **Canal 1** | Onda cuadrada + Barrido (*Sweep*, `NR10`–`NR14`) | Cambia la frecuencia automáticamente de forma ascendente o descendente por hardware. | `SFX_SALTO` (barrido ascendente), `SFX_DISPARO` (barrido descendente rápido) |
| **Canal 2** | Onda cuadrada estándar (*Pulse*, `NR21`–`NR24`) | Genera tonos limpios con distintos anchos de pulso (*duty cycle*) para melodías, arpegios e interfaz. | `SFX_CURSOR`, `SFX_SELECCIONAR`, `SFX_ATRAS`, `SFX_MONEDA`, `SFX_POWERUP`, `SFX_VICTORIA` |
| **Canal 3** | Onda programable (*Wave RAM*, `0xFF30`–`0xFF3F`) | Reproduce una tabla de 32 muestras de 4 bits (onda triangular) ideal para frecuencias graves sin distorsión. | `SFX_CHOQUE` (impacto grave) |
| **Canal 4** | Ruido pseudoaleatorio (*LFSR*, `NR41`–`NR44`) | Usa un registro de desplazamiento de 7 o 15 bits para producir ruido metálico o blanco sin tono fijo. | `SFX_GOLPE` (LFSR 7 bits metálico), `SFX_EXPLOSION` (LFSR 15 bits grave), `SFX_PASO` (ruido corto suave) |

---

## Uso de la biblioteca

1. **`sonidos_init()`:** Enciende la APU (`NR52`), ajusta el volumen maestro (`NR50`), habilita los 4 canales en estéreo (`NR51`) y carga la onda triangular en la *Wave RAM*.
2. **`sonidos_play(id)`:** Dispara cualquiera de los 12 efectos definidos en `SonidoID`.
3. **`sonidos_update()`:** Debe llamarse una vez por cuadro (*frame*) para avanzar los arpegios de varias notas (`SFX_SELECCIONAR`, `SFX_ATRAS`, `SFX_MONEDA`, `SFX_POWERUP`, `SFX_VICTORIA`) sin bloquear el ciclo principal del juego.
4. **`sonidos_stop()`:** Silencia todos los canales inmediatamente.
