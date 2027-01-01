# HydraTT · R1 for S2400

HydraTT adds legato, polyphony and waveform morphing. The four new controls follow the original 29.

[Build and installation](../README.md) · [Measurements R1](HydraTT-resultados.txt)

## Listening test

1. **Neon Bass.** Leave Voices at 1. Hold an A, play the A an octave higher and release just the upper note. The lower note should return. Toggle Legato. When enabled, overlapping notes share the envelope and oscillator phase. Try Glide at 0 and 24 ms.
2. **Hyper Pad.** While silent, set Voices to 4. Play a triad and release one key at a time. Each voice has its own oscillators, noise, envelope and filter. When all voices are busy, the quietest tail goes first, then the oldest voice. Repeated notes at the same pitch share a voice. MIDI channels are merged.
3. **Tables.** Compare 0 and 1 on high notes. Normal mode smooths saw and pulse waves with polyBLEP and adjusts Sync resets for the exact crossing time. Tables uses wavetables with different harmonic counts for saw, pulse and the saw component of Mutant. Existing patches may sound different.
4. **Morph.** Set Wave1 to saw, Wave2 to sine and Bal to −1. Zero FMamt, Sub and Noise. Sweep Morph from 0 to 1. Oscillator 1 moves between the two waveforms at a constant pitch, with or without Tables.

Change Voices between phrases. Switching between mono and poly resets the voices. Reducing the count drops voices outside the new range. The mix scales with the square root of the selected count. The 1–128 range reflects MIDI pitches. Hardware capacity still needs checking. Start at 1 and try 2 and 4 before going higher.

## Panel

| Page | A | B | C | D |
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

## Starting patches

| Control | Neon Bass | Hyper Pad |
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

## Design and verification

The original 29 controls are unchanged. Legato, Voices, Tables and Morph use ports 32–35. The default is mono with the other three controls at zero. Memory is allocated at instantiation and tables are ready before audio processing.

Two ARM64 builds were identical. In QEMU at 44.1 and 48 kHz, the test sequence produced 440, 880 and 440 Hz with Glide at 0 and 16 ms. MIDI at sample 83 produced filtered audio at 84. With 1–4 voices at 48 kHz, splitting events across blocks matched a single block. CC120 silenced the output. Isolated Morph endpoint and midpoint errors were below 0.000001.

With four voices, Tables on and noise off, the Hyper Pad triad matched the sum of the individual notes including tails. For Neon Bass at 48 kHz on MIDI notes 84–108, mean energy at or above 12 kHz was 0.183% previously, 0.121% in R1 with Tables off and 0.107% with Tables on. This includes musical harmonics and cannot isolate aliasing. Emulator times rose about 5.5% and 15.5% respectively. These figures cannot predict S2400 CPU use.

In the [measurement log](HydraTT-resultados.txt), NEON uses −1 for the previous binary, 0 for normal mode and 1 for Tables. An instrumented copy covered allocation failure and retry. Panel layout, sound and performance still need checking on the physical card.

Base revision [TTplugs/HydraTT](https://github.com/TTplugs/HydraTT/tree/34824e9a19b8cd8de0eae691dfc84bc8615770fe).
