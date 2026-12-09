# Intermediario CPU – Periférico de Audio (`FPGBC_sonido`)

Este documento define cómo se conecta la CPU / SoC (`FPGBC_digital_UN`) con el subsistema de audio (`FPGBC_sonido`), siguiendo la organización por capas de `FPGBC_pantalla` (RTL, registros CSR en LiteX, API en C y documentación).

## 1. Enfoque de integración
Al igual que en `FPGBC_pantalla`, el diseño se divide en capas para que el firmware del juego no controle el hardware a bajo nivel:
- **Capa RTL (`rtl/`):** genera la señal de audio/tono por **PWM** y gestiona las salidas hacia la etapa analógica y el amplificador **TC8002D**.
- **Capa de bus / CSR:** expone registros de control y estado desde el SoC hacia el módulo de audio.
- **Capa de software (`sw/`):** ofrece funciones en C para inicializar, reproducir, ajustar volumen/tono o detener el sonido sobre los registros generados.

## 2. Interfaz de control y señales
### Desde el SoC / CSR hacia el bloque de audio
- `clk`, `rst`: reloj y *reset* de control.
- `enable`: habilitación general del periférico.
- `tone_en`: habilita la salida de tono/señal PWM.
- `half_period`: divisor/semiperíodo en ciclos de reloj para la frecuencia.
- `duty`: ciclo útil PWM (nivel de volumen/amplitud).
- `amp_sd_ctrl`: control del pin de *shutdown* del amplificador TC8002D (ahorro de energía y evitar chasquidos).

### Hacia el SoC / CSR
- `active` / estado: retroalimentación básica del estado del periférico.

### Hacia la placa / etapa analógica
- `audio_l`, `audio_r`: salidas PWM hacia el filtrado y etapa de audio.
- `amp_sd`: señal de *shutdown* hacia el amplificador mono Clase AB TC8002D.

## 3. Registros propuestos (a acordar con el SoC)
| Registro / Campo | Acceso | Función |
| :--- | :--- | :--- |
| `CTRL.enable` | RW | Habilita el subsistema de audio. |
| `CTRL.tone_en` | RW | Habilita la generación de tono PWM. |
| `CTRL.amp_sd` | RW | Controla el pin de *shutdown* del TC8002D. |
| `TONE.half_period` | RW | Semiperíodo en ciclos de reloj para definir el tono. |
| `TONE.duty` | RW | Ciclo útil del PWM para el volumen. |
| `STATUS.active` | RO | Indica si el bloque está habilitado. |

## 4. Validaciones pendientes con el equipo
1. **Polaridad de `amp_sd`:** confirmar en esquemático y placa qué nivel lógico habilita y cuál apaga el TC8002D.
2. **Reloj y frecuencia PWM:** verificar la frecuencia de reloj del SoC y el ciclo útil adecuado para el filtro de salida.
3. **API en C (`sonidos.h` / `sonidos.c`):** conectar los efectos del juego a este esquema de control.
