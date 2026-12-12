#!/usr/bin/env bash
# Nine four-second shots at 24 fps. Failed encodes leave the last completed segment intact.
set -euo pipefail
cd "$(dirname "$0")/../.."
work=${1:-.cache/cloud-film}
mkdir -p "$work"
work=$(realpath "$work")
export work
export FFMPEG=${FFMPEG:-ffmpeg}
${CXX:-c++} -std=c++17 -O3 -ffast-math -fno-exceptions -fno-rtti film/cloud/valley.cpp -lm -o "$work/valley"
for texture in peaks moon; do
  "$FFMPEG" -loglevel error -y -i "public/cloud/$texture.png" -pix_fmt rgba -f rawvideo "$work/$texture.rgba"
done
"$work/valley" "$work" 1920 0 "$work/portal.rgb"
"$FFMPEG" -loglevel error -y -f rawvideo -pixel_format rgb24 -video_size 1920x1080 \
  -i "$work/portal.rgb" -frames:v 1 public/cloud/portal.png
segment() {
  local target="$work/shot$1.mp4"
  local first=$((96 * $1))
  if [[ -s $target && $target -nt film/cloud/valley.cpp && $target -nt film/form/studio.hpp &&
        $target -nt public/cloud/peaks.png && $target -nt public/cloud/moon.png ]]; then
    return
  fi
  "$work/valley" "$work" 1920 "$first" "$((first+96))" 24 |
    "$FFMPEG" -loglevel error -y -f rawvideo -pixel_format rgb24 -video_size 1920x1080 \
      -framerate 24 -i pipe:0 -vf 'scale=out_color_matrix=bt709:in_range=full:out_range=tv,format=yuv420p' \
      -colorspace bt709 -c:v libx264 -profile:v high -level:v 4.1 -crf 16 -preset veryfast \
      -threads 2 -g 48 -maxrate 24M -bufsize 32M "$target.tmp.mp4"
  mv "$target.tmp.mp4" "$target"
  echo "Rendered segment $1"
}
export -f segment
seq 0 8 | xargs -n1 -P3 bash -eo pipefail -c 'segment "$1"' _
for n in {0..8}; do echo "file 'shot$n.mp4'"; done > "$work/shots.txt"
python3 film/cloud/music.py "$work/score.wav"
"$FFMPEG" -v error -y -f concat -safe 0 -i "$work/shots.txt" -i "$work/score.wav" \
  -c:v copy -c:a aac -b:a 192k -movflags +faststart "$work/cloud.mp4"
"$FFMPEG" -v error -y -i "$work/cloud.mp4" -vf scale=1600:900 -c:v libvpx-vp9 \
  -crf 22 -b:v 12M -deadline realtime -cpu-used 5 -row-mt 1 -tile-columns 2 -threads 4 \
  -g 48 -c:a libopus -b:a 160k "$work/cloud.webm"
cp "$work"/cloud.{mp4,webm} public/
