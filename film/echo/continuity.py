"""Measure adjacent-frame changes in the two encodes and the cover loop."""
import os
import subprocess
from pathlib import Path
import numpy as np

root = Path(__file__).resolve().parents[2]


def measure(file, count, loop=False):
    data = subprocess.check_output([
        os.getenv('FFMPEG', 'ffmpeg'), '-v', 'error', '-xerror',
        '-i', str(root / file), '-vf', 'scale=192:108', '-pix_fmt',
        'gray', '-f', 'rawvideo', '-'
    ])
    frames = np.frombuffer(data, np.uint8).reshape((-1, 108, 192))
    if len(frames) != count:
        raise ValueError(f"{file} decoded {len(frames)} frames, expected {count}")
    white = np.flatnonzero((frames > 246).mean(axis=(1, 2)) > .90)
    values = frames.astype(np.float32)
    delta = np.abs(np.diff(values, axis=0)).mean(axis=(1, 2))
    peak = int(np.argmax(delta))
    print(file, len(frames), "frames,", len(white), "near-white frames,",
          f"largest mean luma change {delta[peak]:.2f}/255 at {(peak+1)/24:.3f}s")
    if loop:
        print(f"Loop seam {np.abs(values[0]-values[-1]).mean():.2f}/255")
    if len(white):
        raise ValueError(f"Check for flashes near {white[0]/24:.3f}s")


if __name__ == '__main__':
    measure('public/echo.mp4', 1056)
    measure('public/echo.webm', 1056)
    measure('public/echo/record.webm', 192, loop=True)
