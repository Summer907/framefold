#!/usr/bin/env bash
# 14 four-second caches on one 24 Hz timeline. Stop at the first failed pipe.
set -euo pipefail
cd "$(dirname "$0")/../.."
export work=${1:-.cache/dawn-film} FFMPEG=${FFMPEG:-ffmpeg}
mkdir -p "$work" public/dawn
work=$(realpath "$work")
python3 film/dawn/facets.py > "$work/facets.inc"
${CXX:-c++} -I"$work" -std=c++17 -O3 -ffast-math -fno-rtti -fno-exceptions film/dawn/firstlight.cpp -lm -o "$work/firstlight"
export filter='scale=out_color_matrix=bt709:in_range=full:out_range=tv,format=yuv420p'
frame() {
 "$work/firstlight" 1920 "$@"
}
pipe() {
 "$FFMPEG" -v error -y -f rawvideo -video_size 1920x1080 -pixel_format rgb24 -framerate 24 -i pipe:0 "$@"
}
still(){
 frame stills "$1" | pipe -frames:v 1 -c:v libwebp -quality 97 "public/dawn/$2.webp"
}
fresh(){
 [[ -s $1 ]] || return 1
 local src
 for src in src/dawn/mark.svg film/dawn/facets.py film/dawn/*pp film/echo/space.hpp film/silk/light.hpp film/credit.hpp film/dawn/render.sh; do
   [[ $src -nt $1 ]] && return 1
 done
 return 0
}
segment(){
 local start=$(($1*96)) target="$work/block$1.mp4"
 if ! fresh "$target"; then
  frame "$start" "$((start+96))" | pipe -vf "$filter" -colorspace bt709 -c:v libx264 -profile:v high -level:v 4.1 -crf 15 -preset veryfast -threads 2 -g 48 -maxrate 27M -bufsize 36M "$target.tmp.mp4"
  mv "$target.tmp.mp4" "$target"
 fi
 echo "Ready $target"
}
export -f frame pipe segment fresh
still -0.00001 title
still 0 gate
still 55.9583333 return
if ! fresh public/dawn/lens.webm; then
 frame 0 192 loop | pipe -vf "$filter" -colorspace bt709 -c:v libvpx-vp9 -crf 16 -b:v 10M -deadline realtime -cpu-used 4 -row-mt 1 -tile-columns 1 -threads 3 -g 96 "$work/lens.webm"
 cp "$work/lens.webm" public/dawn/
fi
printf '%s\n' {0..13} | xargs -n1 -P"${JOBS:-3}" bash -eo pipefail -c 'segment "$1"' _
for n in {0..13}; do echo "file 'block$n.mp4'"; done > "$work/list.txt"
python3 film/dawn/score.py "$work/dawn.wav"
"$FFMPEG" -v error -y -f concat -safe 0 -i "$work/list.txt" -i "$work/dawn.wav" -c:v copy -c:a aac -b:a 192k -movflags +faststart "$work/dawn.mp4"
cp "$work/dawn.mp4" public/
"$FFMPEG" -v error -y -i "$work/dawn.mp4" -c:v libvpx-vp9 -crf 23 -b:v 11M -deadline realtime -cpu-used 5 -row-mt 1 -tile-columns 2 -threads 4 -g 48 -c:a libopus -b:a 160k "$work/dawn.webm"
cp "$work/dawn.webm" public/
