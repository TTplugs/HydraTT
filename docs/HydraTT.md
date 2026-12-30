# HydraTT · R1 para S2400

Sintetizador con legato, polifonía y transición entre tablas. Los cuatro mandos nuevos siguen a los 29 originales.

[Compilación e instalación](../README.md) · [Mediciones R1](HydraTT-resultados.txt)

## Qué probar

1. **Neon Bass.** Deja Voices a 1. Mantén un la, pulsa el la de la octava superior y suelta solo el segundo. Debe volver el primero. Compara Legato apagado y encendido. Con Legato activo se conserva la envolvente y la fase entre notas solapadas. Prueba Glide a 0 y a 24 ms.
2. **Hyper Pad.** Con el instrumento en silencio, elige Voices a 4 y toca un acorde de tres notas. Suéltalas de una en una. Cada voz tiene sus propios osciladores, ruido, envolvente y filtro. Al agotar las voces se reutiliza primero la cola más débil y después la voz más antigua. Las notas repetidas de la misma altura comparten voz y se mezclan los canales MIDI.
3. **Tables.** Compara 0 y 1 con notas agudas. El modo normal suaviza sierra y pulso con polyBLEP y corrige el reinicio de Sync según el instante del cruce. Tables sustituye la sierra, el pulso y la parte de sierra de Mutant por tablas con distintos números de armónicos. El sonido de los ajustes previos puede cambiar.
4. **Morph.** Pon Wave1 en sierra y Wave2 en seno. Con Bal en −1, FMamt, Sub y Noise a cero, barre Morph de 0 a 1. El primer oscilador pasa de la forma 1 a la forma 2 conservando su afinación. Funciona con y sin tablas.

Cambia Voices entre frases. Cambiar entre mono y polifonía reinicia las voces y bajar el número elimina las que queden fuera. La mezcla se ajusta por la raíz cuadrada del número de voces elegido. El rango 1–128 corresponde a las alturas MIDI disponibles y no garantiza capacidad en la tarjeta. Empieza por 1 y prueba 2 y 4 antes de aumentar.

## Panel

| Página | A | B | C | D |
|---|---|---|---|---|
| 1 | Wave1 | Shape1 | PW1 | Oct1 |
| 2 | Semi1 | Tune1 | Wave2 | Lvl2 |
| 3 | Oct2 | Semi2 | Tune2 | Sync |
| 4 | FMamt | Sub | Noise | Bal |
| 5 | FMode | Cutoff | Reso | FEnv |
| 6 | Attack | Decay | Sust | Rel |
| 7 | LFOrat | LFOdep | Vel | Drive |
| 8 | Glide | Legato | Voices | Tables |
| 9 | Morph | — | — | — |

## Recetas de partida

| Mando | Neon Bass | Hyper Pad |
|---|---|---|
| Wave1 | 0 | 1 |
| Shape1 | 0.35 | 0.54 |
| PW1 | 0.48 | 0.53 |
| Oct1 | -1 | 0 |
| Semi1 | 0 | 0 |
| Tune1 | -3.00 | -5.00 |
| Wave2 | 2 | 4 |
| Lvl2 | 0.64 | 0.88 |
| Oct2 | -1 | 0 |
| Semi2 | 7 | 12 |
| Tune2 | 2.00 | 7.00 |
| Sync | 1 | 0 |
| FMamt | 0.20 | 0.31 |
| Sub | 0.44 | 0.15 |
| Noise | 0.01 | 0.06 |
| Bal | -0.12 | 0.22 |
| FMode | 0 | 1 |
| Cutoff | 1800.00 | 6400.00 |
| Reso | 0.34 | 0.46 |
| FEnv | 18.00 | 29.00 |
| Attack | 2.00 | 40.00 |
| Decay | 420.00 | 1600.00 |
| Sust | 0.74 | 0.68 |
| Rel | 260.00 | 2500.00 |
| LFOrat | 0.40 | 3.10 |
| LFOdep | 0.09 | 0.37 |
| Vel | 0.62 | 0.80 |
| Drive | 0.28 | 0.12 |
| Glide | 24.00 | 8.00 |

## Pruebas y alcance

Se conservaron los 29 mandos originales. Legato, Voices, Tables y Morph ocupan los puertos 32 a 35. El ajuste inicial es mono con Legato, Tables y Morph a cero. La reserva se hace al crear la instancia. Las tablas se preparan antes de procesar audio.

Dos compilaciones ARM64 idénticas. En QEMU a 44,1 y 48 kHz, la secuencia de prueba produjo 440, 880 y 440 Hz con Glide a 0 y 16 ms. El evento MIDI de la muestra 83 produjo audio en la 84 tras el filtro. Con 1 a 4 voces a 48 kHz, repartir los eventos en varios bloques dio la misma salida que enviarlos en uno. CC120 silenció la salida. Los extremos y el punto medio de Morph tuvieron un error inferior a 0,000001 en la prueba aislada.

El acorde de tres notas de Hyper Pad con cuatro voces, tablas activadas y ruido desactivado coincidió con la suma de las tres voces por separado, incluidas las colas. En Neon Bass, a 48 kHz con notas MIDI de 84 a 108, la proporción media de energía desde 12 kHz fue 0,183 % en la versión anterior, 0,121 % en R1 con Tables a cero y 0,107 % con Tables activo. Esa medida incluye armónicos musicales. No aísla el aliasing. Los tiempos del emulador aumentaron aproximadamente un 5,5 % y un 15,5 % respectivamente frente a la versión previa en esa prueba. No predicen el consumo de CPU de la S2400.

En [el registro de medidas](HydraTT-resultados.txt), NEON usa −1 para el binario previo, 0 para el modo normal y 1 para las tablas. La prueba de fallo de reserva y reintento se hizo en una copia instrumentada aparte.

Falta probar el panel, la escucha y el rendimiento en la tarjeta física.

Código base [TTplugs/HydraTT](https://github.com/TTplugs/HydraTT/tree/34824e9a19b8cd8de0eae691dfc84bc8615770fe).
