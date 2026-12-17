#!/bin/sh
# Capture the editor states as PNG files.
#
#   tools/capture.sh [build directory] [destination]
#
# `just screenshots` calls this script. The capture program draws each state
# with the native renderer, writes it as a PPM file and quits. It is silent.
set -eu
cd "$(dirname "$0")/.."
build=${1:-build}
dest=${2:-docs/screenshots}
case "$dest" in /*) ;; *) dest="$PWD/$dest" ;; esac
cmake -S . -B "$build" -DAWAKTH_BUILD_STANDALONE=ON -DAWAKTH_CAPTURE=ON
cmake --build "$build" --target AwakthCapture-jack
mkdir -p "$build/captures" "$dest"
cd "$build/captures"
DPF_SCALE_FACTOR=1 ../bin/AwakthCapture
DPF_SCALE_FACTOR=1.5 AWAKTH_CAPTURE_COVER=1 ../bin/AwakthCapture
for state in awakth-glass-shimmer synth matrix fx linked programs entry sources destinations arp gate fx-active delay divisions patterns filters serial split; do
  ffmpeg -loglevel error -y -i "$state.ppm" -frames:v 1 "$dest/$state.png"
done
