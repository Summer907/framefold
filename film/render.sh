#!/usr/bin/env bash
# Usage: render.sh [temporary folder]. Set CXX and FFMPEG if needed.
set -euo pipefail
cd "$(dirname "$0")/.."
work=${1:-.cache/film}
mkdir -p "$work"
work=$(realpath "$work")
export work
export FFMPEG=${FFMPEG:-ffmpeg}
${CXX:-c++} -O3 -ffast-math -fno-exceptions -fno-rtti film/ocean.cpp -o "$work/ocean" -lm
render_part() {
 local start=$((96*$1))
 local out=$work/part$1.mp4
 if [[ ! -s $out || $out -ot film/ocean.cpp ]]; then
  "$work/ocean" 1920 "$start" "$((start+96))" 24 | "$FFMPEG" -loglevel error -y -f rawvideo -pixel_format rgb24 -video_size 1920x1080 -framerate 24 -i pipe:0 -vf 'scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p' -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:v libx264 -profile:v high -level:v 4.1 -crf 16 -preset veryfast -threads 2 -g 48 -maxrate 20M -bufsize 28M "$out.tmp.mp4"
  mv "$out.tmp.mp4" "$out"
 fi
}
export -f render_part
seq 0 7 | xargs -n1 -P2 bash -eo pipefail -c 'render_part "$1"' _
for n in {0..7}; do echo "file 'part$n.mp4'"; done > "$work/list.txt"
"$FFMPEG" -v error -y -f concat -safe 0 -i "$work/list.txt" -c copy "$work/ocean.mp4"
node film/opening.mjs "$work"
bash film/compose.sh "$work"
