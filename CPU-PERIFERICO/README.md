# FPGBC_sonido — Subsistema de Audio (PWM + Amplificador TC8002D)

Este repositorio contiene el subsistema de audio para la consola **FPGBC**, estructurado por capas siguiendo el estándar de `FPGBC_pantalla` para facilitar su integración con el SoC (`FPGBC_digital_UN`) y el firmware del juego.

## 1. Arquitectura y estructura del repositorio

- **`rtl/audio_top.v`**: bloque RTL en Verilog que genera la señal de audio/tono por **PWM** (al no contar la FPGA con DAC analógico nativo) y controla las salidas físicas `audio_l`, `audio_r` y el pin de *shutdown* (`amp_sd`) del amplificador mono Clase AB **TC8002D**.
- **`gateware/cores/audio_apu.py`** (y `__init__.py`): core de **LiteX** (`LiteXModule`) que instancia `audio_top`, añade sus fuentes RTL automáticamente y expone los registros CSR en el dominio del sistema (`sys`).
- **`sw/audio.h` y `sw/audio.c`**: capa de software en C sobre los registros CSR generados por LiteX (`generated/csr.h`), para que el código del juego controle el audio mediante funciones (`audio_init`, `audio_play_freq`, `audio_stop`, `audio_set_amp`) sin manipular registros crudos.
- **`CPU-PERIFERICO/`**: documentación y notas de diseño del intermediario CPU ↔ periférico (`intermediario_audio.md`).
- **`pruebas_de_sonido/` y `sim/`**: pruebas iniciales de efectos/tonos y simulaciones.

## 2. Registros CSR propuestos (`AudioAPU`)

- **`ctrl` (`CSRStorage`)**:
  - `enable` (1 bit): habilita el subsistema de audio.
  - `tone_en` (1 bit): habilita/silencia la salida de tono PWM.
  - `amp_sd` (1 bit): controla el pin de *shutdown* del amplificador TC8002D.
- **`tone` (`CSRStorage`)**:
  - `half_period` (24 bits): semiperíodo en ciclos de reloj para definir la frecuencia.
  - `duty` (8 bits): ciclo útil PWM (`0..255`) para el nivel/volumen.
- **`status` (`CSRStatus`)**:
  - `active` (1 bit): indica si el periférico está habilitado.

## 3. Qué toca hacer para integrarlo todo

### Equipo del SoC (`FPGBC_digital_UN`)
1. Importar e instanciar `AudioAPU` desde `gateware/cores/audio_apu.py` en el *target* / *top* del SoC (por ejemplo, `self.audio = AudioAPU(platform, pads)`).
2. Revisar y conectar los *pads* físicos (`audio_l`, `audio_r` y `amp_sd`) según la definición de la placa y las restricciones de pines de la FPGA.
3. Compilar el gateware para que LiteX genere el mapa CSR y los encabezados (`generated/csr.h`).

### Equipo de software / juego
1. Incluir `sw/audio.h` y compilar `sw/audio.c` junto con el firmware que ya tiene `generated/csr.h`.
2. Usar las funciones de `audio.h` en lugar de escribir registros directamente, y conectar los efectos de sonido del juego (`sonidos.h` / `sonidos.c`) a esta API.

### Validaciones conjuntas en hardware / placa
1. **Polaridad de `amp_sd` (TC8002D):** verificar en el esquemático y en pruebas en placa qué nivel lógico habilita y cuál apaga el amplificador para evitar chasquidos o consumo en reposo.
2. **Reloj y PWM:** confirmar la frecuencia del reloj del sistema (`sys_clk_hz`) y el rango de `duty` adecuado para la etapa de filtrado y salida.
3. **Nombres finales de CSR y *pads*:** ajustar nombres/campos si el SoC o el firmware ya manejan una convención distinta.
