#!/usr/bin/env bash
# Starts Xenoblade Chronicles: Definitive Edition. Settings, saves, mods and caches are in run/.
cd "$(dirname "$0")" || exit 1
TOP=$PWD
mkdir -p run && cd run || exit 1
for f in nxrt.ini controls.ini; do [ -e $f ] || { cp "$TOP/defaults/$f" $f.new && mv $f.new $f; } || { echo "ERROR: could not write run/$f" >&2; exit 1; }; done

# MangoHud's Vulkan layer crashes the port. XC1_MANGOHUD=1 tries it anyway.
if [ "${XC1_MANGOHUD:-0}" != 1 ]; then export MANGOHUD=0 DISABLE_MANGOHUD=1; fi
export NXRT_NVN_FRONT_FACE_MODE=2
export NXRT_NVN_QUAD_SPLIT=16
export NXRT_IPC_STUB_RESULT=0
export XC1_301_BOOTPARAM=1 XC1_301_VAMM=1 XC1_301_OPUS=1 XC1_301_AUDIO=1
export NXRT_FS_SAVE_DIR="$PWD/save" NXRT_INI="$PWD/nxrt.ini" NXRT_AUDIO_SINK=${NXRT_AUDIO_SINK:-auto}

exec "$TOP/build/boot/xc1_boot" --exefs "$TOP/dump/exefs" --gfx window "$@"
