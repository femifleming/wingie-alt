#!/bin/sh
# Build all eight firmwares (or the ones named) into dist/.
#   tools/build.sh            -> all
#   tools/build.sh 8          -> just Fish
set -e
cd "$(dirname "$0")/.."
FQBN="esp32:esp32:esp32:PartitionScheme=default,FlashMode=dio,FlashFreq=80"
VERSION=$(cat VERSION 2>/dev/null || echo 1.0.0)
SLUGS="1:wingiequantus 2:knot 3:fourbit 4:ground 5:relabi 6:metastaseis 7:talkingdrum 8:fish"
mkdir -p dist build
# keep this machine's folder names out of the images (assert and log strings carry source paths)
PMAP="-fmacro-prefix-map=$HOME/Library/Arduino15/packages/esp32=esp32 -fmacro-prefix-map=$HOME=."
for pair in $SLUGS; do
  id=${pair%%:*}; slug=${pair#*:}
  if [ $# -gt 0 ]; then case " $* " in *" $id "*|*" $slug "*) ;; *) continue ;; esac; fi
  echo "== $id $slug"
  out="build/fw$id"
  arduino-cli compile --fqbn "$FQBN" --clean \
    --build-property "compiler.c.extra_flags=$PMAP" \
    --build-property "compiler.cpp.extra_flags=-DWA_FW=$id -DWA_VERSION=\"$VERSION\" -O2 $PMAP" \
    --output-dir "$out" --warnings default firmware/WingieAlt 2>&1 | grep -E "error|warning: unused|Sketch uses|Global variables" || true
  test -f "$out/WingieAlt.ino.bin" || { echo "build $slug failed"; exit 1; }
  # one merged image per firmware, written at 0x0 (bootloader + partitions + boot_app0 + app)
  ESPTOOL=$(ls ~/Library/Arduino15/packages/esp32/tools/esptool_py/*/esptool | tail -1)
  BOOT0=$(ls ~/Library/Arduino15/packages/esp32/hardware/esp32/2.0.4/tools/partitions/boot_app0.bin)
  "$ESPTOOL" --chip esp32 merge_bin -o "dist/wingie-alt-$id-$slug.bin" \
    --flash_mode dio --flash_freq 80m --flash_size 4MB \
    0x1000 "$out/WingieAlt.ino.bootloader.bin" 0x8000 "$out/WingieAlt.ino.partitions.bin" \
    0xe000 "$BOOT0" 0x10000 "$out/WingieAlt.ino.bin" >/dev/null
  echo "   -> dist/wingie-alt-$id-$slug.bin"
done
