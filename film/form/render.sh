#!/usr/bin/env bash
# Render the geometric theme as eight resumable four-second segments.
set -euo pipefail
cd "$(dirname "$0")/../.."
work=${1:-.cache/form-film}
mkdir -p "$work"
export work=$(realpath "$work")
export FFMPEG=${FFMPEG:-ffmpeg}
${CXX:-c++} -O3 -ffast-math -fno-exceptions -fno-rtti film/form/machine.cpp -lm -o "$work/machine"

render_segment() {
  local start=$((96*$1))
  local target="$work/segment$1.mp4"
  if [[ -s $target && $target -nt film/form/machine.cpp && $target -nt film/form/studio.hpp ]]; then
    return
  fi
  "$work/machine" 2304 "$start" "$((start+96))" 24 |
    "$FFMPEG" -loglevel error -y -f rawvideo -pixel_format rgb24 -video_size 2304x1296 -framerate 24 -i pipe:0 \
      -vf 'scale=1920:1080:flags=lanczos:in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p' \
      -colorspace bt709 -c:v libx264 -profile:v high -level:v 4.1 -crf 16 -preset veryfast -threads 2 \
      -g 48 -maxrate 18M -bufsize 27M "$target.tmp.mp4"
  mv "$target.tmp.mp4" "$target"
  echo "Rendered segment $1"
}
export -f render_segment
seq 0 7 | xargs -n1 -P2 bash -eo pipefail -c 'render_segment "$1"' _
for i in {0..7}; do echo "file 'segment$i.mp4'"; done > "$work/segments.txt"
python3 film/form/music.py "$work/music.wav"
"$FFMPEG" -v error -y -f concat -safe 0 -i "$work/segments.txt" -i "$work/music.wav" \
  -c:v copy -c:a aac -b:a 192k -movflags +faststart "$work/form.mp4"
"$FFMPEG" -v error -y -i "$work/form.mp4" -vf scale=1600:900 -c:v libvpx-vp9 -crf 23 -b:v 10M \
  -deadline realtime -cpu-used 5 -row-mt 1 -tile-columns 2 -threads 4 -g 48 -c:a libopus -b:a 160k "$work/form.webm"
for keyframe in 0 31.95; do
  "$work/machine" 2304 "$keyframe" "$work/frame.ppm"
  "$FFMPEG" -v error -y -i "$work/frame.ppm" -vf 'scale=1920:1080:flags=lanczos' "public/form-$keyframe.png"
done
cp "$work"/form.{mp4,webm} public/
