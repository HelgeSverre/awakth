#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
riff=${1:-anthem}
case "$riff" in
  anthem|nu-nrg|moon) ;;
  *) echo "Choose anthem, nu-nrg or moon" >&2; exit 2 ;;
esac
manifest="${AWAKTH_HOST_DIR:-../vst-host}/Cargo.toml"
test -f "$manifest" || { echo "Set AWAKTH_HOST_DIR to the vst-host checkout" >&2; exit 1; }

export CARGO_TARGET_DIR="$PWD/build/host" CARGO_PROFILE_DEV_DEBUG=0 CARGO_INCREMENTAL=0
cargo build --locked --manifest-path "$manifest" -p vst3-host --example trance_timeline_demo
run=$(mktemp -d "$PWD/build/host-run.XXXXXXXX")
# The example tries afplay after writing the WAV. Limit the child process to
# the example directory so the smoke test stays silent.
examples="$CARGO_TARGET_DIR/debug/examples"
if ! TMPDIR="$run" PATH="$examples" RIFF="$riff" "$examples/trance_timeline_demo" \
     "$PWD/output/Awakth.vst3" > "$run/log" 2>&1; then
    cat "$run/log"
    exit 1
fi
cat "$run/log"
grep -q "loaded: Awakth" "$run/log"
grep -q "cutoff sweep on" "$run/log"
awk '/peak amplitude/ && $NF+0>0 && $NF+0<100 {sound=1} END {exit !sound}' "$run/log"
test -s "$run/trance_timeline_demo.wav"
mv "$run/trance_timeline_demo.wav" "output/Awakth-$riff.wav"
echo "Rendered output/Awakth-$riff.wav"
