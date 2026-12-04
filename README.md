# wingie-alt

Eight alternative firmwares for the [Meng Qi Wingie2](https://github.com/mengqimusic/Wingie2), drawn from ritual sonic
acts, the Ciat-Lonbarde instruments, Xenakis, Lucier, relabi and the ground beneath our feet. The eighth is a small
language to write your own.

| | firmware | image (from the releases page, or `tools/build.sh`) |
|---|---|---|
| 1 | Wingiequantus | `wingie-alt-1-wingiequantus.bin` |
| 2 | Knot | `wingie-alt-2-knot.bin` |
| 3 | Four Bit Modulo | `wingie-alt-3-fourbit.bin` |
| 4 | Tuned to the Ground | `wingie-alt-4-ground.bin` |
| 5 | Relabi | `wingie-alt-5-relabi.bin` |
| 6 | Metastaseis | `wingie-alt-6-metastaseis.bin` |
| 7 | Talking Drum | `wingie-alt-7-talkingdrum.bin` |
| 8 | Fish for Wingie (the language; programs in `fish/`) | `wingie-alt-8-fish.bin` |

The manual is [`manual/wingie-alt-manual.pdf`](manual/wingie-alt-manual.pdf); `demos/` has a short recording of each
firmware, rendered on a computer from the same code that runs on the Wingie.

## How far these have been tested

Every firmware builds for the Wingie's ESP32 with the toolchain Meng Qi uses (Arduino ESP32 core 2.0.4), and the sound
engine of every firmware runs in a test suite on a computer: 382 checks, including a sample-for-sample comparison with
the stock resonator (within 0.05 dB). **They have not yet been run on a Wingie.** The first time you flash one, run
`python3 tools/smoke.py`: it reports the real CPU load on your unit.

## Flashing

Put the downloaded images in a `dist/` folder inside this one (that is where `tools/flash.sh` looks), then connect the
Wingie with a USB-C data cable.

```
tools/flash.sh fish                       # or 1-8, or a name: wingiequantus, knot, fourbit, ground,
                                          # relabi, metastaseis, talkingdrum, fish
tools/flash.sh 4 /dev/cu.usbserial-110    # name the port if there are several
```

The eight images are on the [releases page](https://github.com/femifleming/wingie-alt/releases) (or build them with
`tools/build.sh`, below, which writes them to `dist/`). They are complete (bootloader, partition table and app in one file, written at address 0), so any
ESP32 flasher works:
`esptool.py --chip esp32 --baud 460800 write_flash --flash_mode dio --flash_freq 80m --flash_size 4MB 0x0 dist/wingie-alt-8-fish.bin`.
Use 460800 baud. To go back to the stock firmware use Meng Qi's web flasher (`Tools/wingie_flasher.html` in his
repository); the stock settings live in a different place and are untouched.

## Building

```
tools/build.sh        # all eight into dist/ (arduino-cli, esp32 core 2.0.4)
tools/build.sh 8      # just Fish
tools/test.sh         # the host tests
```

One sketch (`firmware/WingieAlt`) builds every firmware; `personalities/` holds what makes each one itself, `engine/`
what they share, `host/` the computer-side rig that renders the demos.

## Credits and licence

Built on Meng Qi's open-source Wingie2 firmware: the pins, codec setup and resonator maths are his, ported to C++
(`tests/stock/` keeps his Faust source for the comparison test). GPLv3, as his is (`LICENSE`).
