# FPGBC_sonido

Aquí está el bloque de sonido de la consola FPGBC. Lo organizamos igual que el repositorio de la pantalla (`FPGBC_pantalla`) para que todos trabajemos bajo la misma estructura y sea más fácil conectarlo.

El sonido se genera con PWM (porque la FPGA no tiene salida analógica directa) y pasa por el amplificador TC8002D. Para mantenerlo ordenado, el código está dividido en tres partes: la lógica en Verilog dentro de `rtl/audio_top.v`, la conexión con LiteX (registros CSR) en `gateware/cores/audio_apu.py`, y las funciones en C en `sw/audio.h` y `sw/audio.c` para usar el sonido desde el código del juego sin tocar registros a mano. En `CPU-PERIFERICO/` dejamos las notas del puente entre la CPU y el audio, y en `pruebas_de_sonido/` y `sim/` siguen las pruebas anteriores.

Para integrarlo todo, los compañeros del SoC (`FPGBC_digital_UN`) deben importar `AudioAPU`, conectarlo en su diseño y enlazar las señales de salida (`audio_l`, `audio_r` y `amp_sd`) con los pines de la placa al compilar. Por su parte, quienes trabajan en el juego o firmware pueden usar las funciones de `sw/audio.h` y `sw/audio.c` para reproducir o detener sonidos.

Por último, entre todos hay que probar en la placa cómo responde el amplificador TC8002D (especialmente qué valor apaga o enciende el pin `amp_sd` sin hacer chasquidos), revisar la frecuencia del reloj y ajustar nombres de señales o registros si el SoC ya usa otros.
