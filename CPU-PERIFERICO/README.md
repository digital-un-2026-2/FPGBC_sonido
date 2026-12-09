# Interconexión CPU – Periférico de Audio (`CPU-PERIFERICO`)

Esta carpeta documenta y organiza el puente entre el procesador/SoC (`FemtoRV32` / bus y registros CSR en LiteX dentro de `FPGBC_digital_UN`) y el subsistema de audio de `FPGBC_sonido`.

## 1. Situación actual
- El núcleo del SoC (`femtorv32_intermissum` / LiteX) expone direccionamiento de memoria y registros de control/estado (CSR) en el dominio `sys`.
- El subsistema de audio genera la señal mediante **PWM** (al no contar la FPGA con DAC analógico nativo) y controla el pin de *shutdown* (`SD`) del amplificador analógico mono Clase AB **TC8002D** hacia las salidas físicas (`audio_l`, `audio_r`, `amp_sd`).
- Se requiere un bloque intermediario / *wrapper* (y su capa de control/CSR + API en C) para traducir las órdenes de la CPU hacia la generación de sonido y el estado del amplificador.

## 2. Señales y controles clave del intermediario
- **Reloj y *reset*:** sincronización con el dominio del SoC (`clk`, `rst` / `rst_n`).
- **Control del amplificador (`TC8002D`):** habilitación/apagado (`SD`) desde registro para evitar chasquidos y ahorrar energía.
- **Parámetros de sonido / PWM:** habilitación, frecuencia/tono o muestra y ciclo útil (*duty* / volumen).
- **Salidas físicas:** `audio_l`, `audio_r` y `amp_sd`.

## 3. Archivos relacionados en el repositorio
- `rtl/audio_top.v` y `top.v` / `top2.v`: lógica de tono/PWM y pruebas iniciales.
- `docs/amplificador_tc8002d.md`: detalles del amplificador y control de *shutdown*.
- `pruebas_de_sonido/`: `sonidos.h`, `sonidos.c` y `main.c`.
