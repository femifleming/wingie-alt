#!/bin/sh
# Flash one firmware onto a Wingie2 over USB.
#   tools/flash.sh 8              (auto-detects the port)
#   tools/flash.sh fish /dev/cu.usbserial-110
# Uses 460800 baud: 921600 is unreliable on the Wingie's CH340.
set -e
cd "$(dirname "$0")/.."
sel=${1:?usage: flash.sh <1-8 or name> [port]}
img=$(ls dist/wingie-alt-*.bin | grep -E "wingie-alt-($sel-|[0-9]-$sel\.bin)" | head -1)
[ -n "$img" ] || { echo "no image for '$sel' in dist/ (run tools/build.sh)"; exit 1; }
port=${2:-$(ls /dev/cu.usbserial* /dev/cu.wchusbserial* 2>/dev/null | head -1)}
[ -n "$port" ] || { echo "no Wingie found: plug it in over USB-C (data cable)"; exit 1; }
ESPTOOL=$(ls ~/Library/Arduino15/packages/esp32/tools/esptool_py/*/esptool 2>/dev/null | tail -1)
[ -n "$ESPTOOL" ] || ESPTOOL=esptool.py
echo "flashing $img -> $port"
"$ESPTOOL" --chip esp32 --port "$port" --baud 460800 write_flash \
  --flash_mode dio --flash_freq 80m --flash_size 4MB 0x0 "$img"
echo "done. the Wingie restarts by itself."
