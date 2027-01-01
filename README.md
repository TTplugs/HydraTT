# HydraTT · LV2 for S2400

Polyphonic wavetable synth with legato and smooth transitions between tables. The four new controls follow the original 29.

[Panel and listening guide](docs/HydraTT.md) · [R1 measurements](docs/HydraTT-resultados.txt)

## Build and install

On ARM64 Linux, install GNU Make, GCC, G++, pkg-config and the LV2 development headers. Run the following command from a clean checkout.

```sh
make -j1 all
```

The `.lv2` folders are in the project root. Copy each complete plugin folder to the card’s plugin directory, including the `.so` library, `manifest.ttl` and the other `.ttl` file. Move previous versions outside the scan path to avoid duplicate URIs. Rescan the plugins and start at low volume.

## Verification

The R1 ARM64 builds were tested under QEMU at 44.1 and 48 kHz. See the listening guides for settings and measurements. The panel, sound and CPU load still need checking on a physical S2400.

[Previous README](https://github.com/TTplugs/HydraTT/blob/34824e9a19b8cd8de0eae691dfc84bc8615770fe/README.md)
