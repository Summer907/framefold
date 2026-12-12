#!/usr/bin/env bash
set -euo pipefail
work=$(realpath "$1")
ff=${FFMPEG:-ffmpeg}
"$ff" -v error -y -i "$work/ocean.mp4" -frames:v 1 "$work/surface.png"
"$ff" -v error -y -i "$work/surface.png" -framerate 24 -i "$work/opening/%03d.png" \
  -filter_complex "[0:v]scale=3840:2160,zoompan=z='1+0.22*pow(1-on/72,2)':x='iw/2-iw/zoom/2':y='ih/2-ih/zoom/2':d=72:s=1920x1080:fps=24[sea];[sea][1:v]overlay=format=rgb,scale=in_range=full:out_range=tv:out_color_matrix=bt709,format=yuv420p" \
  -colorspace bt709 -color_primaries bt709 -color_trc bt709 -c:v libx264 -profile:v high -level:v 4.1 -crf 14 -preset veryfast -threads 3 -g 48 -frames:v 72 "$work/opening.mp4"
printf "file 'opening.mp4'\nfile 'ocean.mp4'\n" > "$work/join.txt"
python3 film/score.py "$work/score.wav"
"$ff" -v error -y -f concat -safe 0 -i "$work/join.txt" -i "$work/score.wav" -map 0:v -map 1:a -c:v copy -c:a aac -b:a 192k -movflags +faststart "$work/tide.mp4"
"$ff" -v error -y -i "$work/tide.mp4" -vf scale=1600:900 -c:v libvpx-vp9 -crf 23 -b:v 10M -deadline realtime -cpu-used 5 -row-mt 1 -tile-columns 2 -threads 4 -g 48 -c:a libopus -b:a 160k "$work/tide.webm"
cp "$work"/tide.{mp4,webm} public/
echo "export const bakedKey = '$(cat "$work/signature")'" > src/baked.ts
