# Especificación del Intermediario CPU – Periférico de Audio

Este documento define la interfaz y las responsabilidades del bloque intermediario entre el SoC (`FPGBC_digital_UN`) y el subsistema de audio (`FPGBC_sonido`).

## 1. Función del intermediario
El intermediario traduce las órdenes generadas por la CPU / bus del SoC en señales de control para la etapa digital de sonido (generación de tono/onda y modulación **PWM**) y para el control del amplificador analógico **TC8002D**.

Su objetivo es que el firmware del juego interactúe mediante registros o funciones en C sin depender directamente del conteo de ciclos del PWM ni del cableado físico del amplificador.

## 2. Señales de la interfaz

### Entradas desde el SoC / bus
- `clk`, `rst` (o `rst_n`): reloj y *reset* del dominio de control.
- `enable`: habilitación general del periférico de audio.
- `tone_en`: habilita o silencia la generación de tono/señal PWM.
- `half_period` / divisor de frecuencia: define la frecuencia de la señal generada a partir de `clk`.
- `duty` / nivel de volumen: controla el ciclo útil del PWM.
- `amp_sd_ctrl`: bit de control para el pin de *shutdown* del amplificador TC8002D.

### Salidas hacia el SoC / bus
- `status` / `ready`: estado básico del periférico hacia registros de lectura del SoC.

### Salidas hacia la FPGA / etapa analógica
- `audio_l`, `audio_r`: señales PWM de salida hacia el filtrado y etapa de audio.
- `amp_sd`: control de *shutdown* del amplificador TC8002D.

## 3. Propuesta de registros de control (a acordar con el SoC)
| Registro / Campo | Acceso | Descripción |
| :--- | :--- | :--- |
| `CTRL.enable` | RW | Habilita el módulo de audio. |
| `CTRL.tone_en` | RW | Habilita la salida de tono PWM. |
| `CTRL.amp_sd` | RW | Controla el estado de *shutdown* del TC8002D. |
| `TONE.half_period` | RW | Semiperíodo en ciclos de reloj para fijar la frecuencia. |
| `TONE.duty` | RW | Ciclo útil del PWM (volumen/amplitud). |
| `STATUS.active` | RO | Indica si el periférico está activo. |

## 4. Puntos por validar con el equipo
1. **Polaridad de `amp_sd`:** verificar en el esquemático y en la placa qué nivel lógico habilita y cuál apaga el TC8002D para evitar chasquidos o consumo innecesario.
2. **Frecuencia de reloj y PWM:** confirmar el reloj de entrada desde el SoC y el ciclo útil adecuado para el filtro de salida.
3. **Integración con `sonidos.h` / `sonidos.c`:** mapear los efectos (`SFX_*`) a configuraciones de frecuencia, duración y habilitación del amplificador.
