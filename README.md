# FPGBC_sonido
Módulo de Sonido para la FPGBC (Game Boy Color)  
Asignatura: Electrónica Digital II - Universidad Nacional de Colombia (2026-2)

## Integrantes
- Cristian Camilo Niño Gutierrez (1000789572)
- Edyson Fabian Vargas Camargo (1022931354)
- Ana Gabriela Caicedo Cangrejo (1000324490)

## 📋 Tabla de Contenidos
1. [Descripción General](#1-descripción-general)
2. [Arquitectura y Diagrama de Bloques](#2-arquitectura-y-diagrama-de-bloques)
3. [Ingeniería Inversa: Subsistema de Audio (APU)](#3-ingeniería-inversa-subsistema-de-audio-apu)
4. [Análisis del Esquemático y Conexiones Físicas](#4-análisis-del-esquemático-y-conexiones-físicas)
5. [Integración CPU–Periférico y Software de Pruebas](#5-integración-cpuperiférico-y-software-de-pruebas)
6. [Estructura del Repositorio](#6-estructura-del-repositorio)

---

## 1. Descripción General
Este repositorio contiene el diseño, la documentación teórica y la implementación en hardware y software del subsistema de sonido (APU) para el proyecto **FPGBC** sobre una FPGA **Gowin GW2AR-18 (EQ144)**. El módulo se encarga de sintetizar digitalmente los canales de audio de la Game Boy Color, exponer su control hacia el procesador mediante registros mapeados en memoria y gestionar la interfaz de conversión y amplificación hacia el hardware físico.

---

## 2. Arquitectura y Diagrama de Bloques 
En esta sección se muestra cómo sale el sonido del sistema y los dos caminos que puede tomar: ir hacia el **jack** (audífonos) o hacia el **parlante** de la Game Boy Color.

<img width="1455" height="700" alt="image" src="https://github.com/user-attachments/assets/d8dbf5bb-4ce8-4de7-93f8-f459ce29f5d1" />


- **Caminos de salida:** Muestra cómo se divide el audio para ir al jack o al parlante.

<img width="706" height="593" alt="image" src="https://github.com/user-attachments/assets/05c26bd8-0c05-47db-b47e-fba355a108b8" />

- **Bloques y señales:** Detalla los bloques que manejan el sonido y las señales que controlan cuándo se activa cada salida.

<img width="637" height="513" alt="image" src="https://github.com/user-attachments/assets/e1c8c43f-e31f-4b3e-bc31-aa253edf6463" />


- **Vista general:** Resume cómo se conecta todo el sistema de sonido con el resto del proyecto.

  <img width="606" height="256" alt="image" src="https://github.com/user-attachments/assets/cabf3ffc-e402-4c3f-a849-dbdd774c7dfb" />

- **Esquema de contexto.**

<img width="1080" height="981" alt="IMG_20261214_103017" src="https://github.com/user-attachments/assets/a1c675b4-a0bf-4b7c-8d0b-69da91e6ac8f" />


- **Camino de datos.**


---

## 3. Ingeniería Inversa: Subsistema de Audio (APU)
A partir del análisis del hardware original de la Game Boy Color y las especificaciones técnicas de la APU, se identificaron los 4 canales independientes de síntesis de sonido:
- **Canal 1 (Onda Cuadrada con Sweep):** Genera tonos cuadrados con control de barrido de frecuencia (*sweep*) y envolvente de volumen (*envelope*).
- **Canal 2 (Onda Cuadrada simple):** Genera tonos cuadrados con ciclo de trabajo configurable y envolvente, sin barrido de frecuencia.
- **Canal 3 (Tabla de Ondas):** Reproduce patrones de onda personalizados de 32 muestras almacenados en la RAM interna de onda (*Wave RAM*).
- **Canal 4 (Ruido Blanco):** Genera efectos de percusión y ruido mediante un registro de desplazamiento con retroalimentación lineal (LFSR).

---

## 4. Análisis del Esquemático y Conexiones Físicas

El montaje físico de la etapa de audio en la FPGBC requiere una correcta interconexión entre los pines digitales de propósito general (GPIO) de la FPGA y los componentes analógicos de potencia, filtrado y detección. A partir del análisis del esquemático y la verificación en laboratorio realizada sobre la tarjeta, se identifican las siguientes rutas y funciones clave:

### 4.1. Enrutamiento de Audio, Apagado y Control de Volumen
En la implementación sobre el PCB, la FPGA gestiona la salida de audio, el estado de energía del amplificador y el ajuste de volumen mediante las siguientes conexiones físicas:

- **Señales de Audio Activas (Pines 57 y 56 FPGA):** Rutas de salida de audio desde la FPGA hacia la etapa analógica y el conector de audífonos / salida de audio.
- **Control Lógico de Apagado (Pin 58 FPGA → Pin 1 TC8002D):** El pin 58 de la FPGA controla la señal de *shutdown* conectada al pin 1 del amplificador TC8002D; al llevar esta línea a nivel bajo (`0`), se activa el modo de apagado del amplificador para reducir el consumo energético.
- **Control de Volumen (Pines 120, 119 y 121 FPGA):** Entradas o líneas de control asociadas al sistema de subir y bajar volumen en el hardware.
- **Líneas de Alimentación y Referencia:** Conexiones como Pin 1 `FPGA_Vcc` y los puntos de tierra `GND`, indispensables para fijar los voltajes de referencia y evitar ruido eléctrico.

### 4.2. Tabla Resumen de Pines y Conexiones

| Pin / Componente | Nombre o Función | Descripción en el Sistema / Conexión |
| :--- | :--- | :--- |
| **Pin 57 y 56 FPGA** | Canales de Audio | Salidas de audio desde la FPGA hacia la etapa analógica y el conector de salida / audífonos. |
| **Pin 58 FPGA** | Control de Apagado (Shutdown) | Conecta con el Pin 1 del TC8002D; al ponerse en nivel bajo (`0`), activa el apagado del amplificador para reducir el consumo energético. |
| **Pin 1 del TC8002D** | Control de Apagado | Recibe la señal de control desde el Pin 58 de la FPGA para habilitar o apagar el amplificador de potencia. |
| **Pines 120, 119 y 121 FPGA** | Control de Volumen | Líneas asociadas al sistema de subir y bajar volumen en el hardware. |
| **Pin 1 FPGA_Vcc** | Alimentación | Línea de voltaje (VCC) para alimentar y estabilizar los componentes de la etapa analógica. |
| **GND** | Tierra | Planos de masa comunes para la referencia de voltajes y mitigación de ruido. |

### 4.3. Etapa de Filtrado RC y Amplificación (TC8002D)
- **Filtro Paso-Bajo (RC):** Las señales moduladas por ancho de pulsos (PWM) provenientes de la FPGA atraviesan los componentes pasivos SMD para suprimir las altas frecuencias de conmutación y convertirlas en una onda de voltaje analógica continua.
- **Acoplamiento al Amplificador TC8002D:** La señal condicionada ingresa a las terminales del amplificador Clase AB (TC8002D), el cual se encarga de elevar la potencia para entregar la salida diferencial (`VO1` y `VO2`) hacia el altavoz o el jack según corresponda.

---

## 5. Integración CPU–Periférico y Software de Pruebas
Además del núcleo digital en Verilog, el repositorio integra la capa de comunicación con el procesador del SoC y las rutinas de validación en software:
- **Wrapper de Bus / Gateware (`CPU-PERIFERICO/gateware/`):** Implementado en Python (`audio_apu.py`), encapsula el módulo RTL (`audio_top.v`) y lo conecta al bus del sistema mediante registros mapeados en memoria.
- **Driver de Bajo Nivel (`CPU-PERIFERICO/sw/`):** Contiene las funciones en C (`audio.c` y `audio.h`) para configurar frecuencias, controlar canales y habilitar la salida de audio desde firmware.
- **Validación Sonora (`pruebas_de_sonido/`):** Incluye el programa principal (`main.c`) y las secuencias de prueba (`sonidos.c`, `sonidos.h`) utilizadas para verificar la reproducción de tonos y efectos directamente sobre la placa.

---

## 6. Estructura del Repositorio
- `rtl/`: Descripción de hardware en Verilog correspondiente a la lógica digital de la APU (`audio_top.v`), complementada por los módulos superiores `top.v` y `top2.v` en la raíz.
- `CPU-PERIFERICO/`: Integración de la APU como periférico del procesador, organizada en `gateware/` (`audio_apu.py`), `rtl/` (`audio_top.v`) y `sw/` (`audio.c`, `audio.h`).
- `pruebas_de_sonido/`: Código en C (`main.c`, `sonidos.c`, `sonidos.h`) y guía de uso para ejecutar pruebas auditivas en hardware.
- `sim/`: Bancos de pruebas en Verilog (`tb_audio_top.v`, además de `top_TB.v` y trazas `.vcd`/`.gtkw` en la raíz) para la verificación funcional y temporal.
- `docs/`: Documentación técnica y análisis del amplificador de potencia (`amplificador_tc8002d.md`).
- **Configuración y compilación (raíz):** `gw2ar_eq144.cst` (asignación de pines físicos de la FPGA), `gw2ar_eq144.sdc` (restricciones de reloj) y `Makefile` (automatización de simulación y síntesis).
