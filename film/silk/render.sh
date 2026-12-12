#!/usr/bin/env bash
# Build title, bookends, nine resumable shots and both final encodes.
set -euo pipefail
cd "$(dirname "$0")/../.."
work=${1:-.cache/silk-film}
mkdir -p "$work" public/silk
work=$(realpath "$work")
export work FFMPEG=${FFMPEG:-ffmpeg}
${CXX:-c++} -std=c++17 -O3 -ffast-math -fno-exceptions -fno-rtti film/silk/nocturne.cpp -lm -o "$work/nocturne"
raw=(-v error -y -f rawvideo -pixel_format rgb24 -video_size 1920x1080 -framerate 24 -i pipe:0)
filter='scale=out_color_matrix=bt709:in_range=full:out_range=tv,format=yuv420p'
still(){
  "$work/nocturne" 1920 "$1" | "$FFMPEG" "${raw[@]}" -frames:v 1 -c:v libwebp -quality 96 "public/silk/$2.webp"
}
still -1 title
still 0 chrysalis
still 35.958333333 bloom
fresh(){
  [[ -s $1 ]] || return 1
  local src
  for src in film/silk/*pp film/credit.hpp film/silk/render.sh; do
    [[ $src -nt $1 ]] && return 1
  done
  return 0
}
export filter
segment(){
  local target="$work/shot$1.mp4" first=$((96 * $1))
  local raw=(-v error -y -f rawvideo -pixel_format rgb24 -video_size 1920x1080 -framerate 24 -i pipe:0)
  if [[ $1 == 9 ]]; then
    target="$work/flight.webm"
    if ! fresh "$target"; then
      "$work/nocturne" 1920 0 192 loop | "$FFMPEG" "${raw[@]}" -vf "$filter" -colorspace bt709 \
        -c:v libvpx-vp9 -crf 18 -b:v 9M -deadline realtime -cpu-used 4 -row-mt 1 -tile-columns 1 \
        -threads 2 -g 96 "$work/title.tmp.webm"
      mv "$work/title.tmp.webm" "$target"
    fi
    cp "$target" public/silk/
  elif ! fresh "$target"; then
    "$work/nocturne" 1920 "$first" "$((first+96))" | "$FFMPEG" "${raw[@]}" \
      -vf "$filter" -colorspace bt709 -c:v libx264 -profile:v high -level:v 4.1 -crf 15 \
      -preset veryfast -threads 2 -g 48 -maxrate 26M -bufsize 36M "$target.tmp.mp4"
    mv "$target.tmp.mp4" "$target"
  fi
  echo "Ready $target"
}
export -f segment fresh
printf '%s\n' 9 {0..8} | xargs -n1 -P"${JOBS:-3}" bash -eo pipefail -c 'segment "$1"' _
for n in {0..8}; do echo "file 'shot$n.mp4'"; done > "$work/shots.txt"
python3 film/silk/music.py "$work/score.wav"
"$FFMPEG" -v error -y -f concat -safe 0 -i "$work/shots.txt" -i "$work/score.wav" \
  -c:v copy -c:a aac -b:a 192k -movflags +faststart "$work/silk.mp4"
cp "$work/silk.mp4" public/
"$FFMPEG" -v error -y -i "$work/silk.mp4" -vf scale=1600:900 -c:v libvpx-vp9 \
  -crf 21 -b:v 12M -deadline realtime -cpu-used 5 -row-mt 1 -tile-columns 2 -threads 4 \
  -g 48 -c:a libopus -b:a 160k "$work/silk.webm"
cp "$work/silk.webm" public/
