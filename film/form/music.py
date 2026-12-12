"""Thirty-two seconds of tuned mallets, brush noise and a clockwork bass."""
import sys
import wave
import numpy as np
from scipy.signal import butter, sosfilt

rate = 48000
tau = 2 * np.pi
random = np.random.default_rng(27)
track = np.zeros((32 * rate, 2))


def seconds(duration):
    return np.arange(round(duration * rate)) / rate


def add(at, samples, pan=0):
    start = round(at * rate)
    window = track[start:start + len(samples)]
    window += samples[:len(window), None] * np.sqrt([1 - pan, 1 + pan])


def mallet(at, midi, level, pan, duration=1.25):
    t = seconds(duration)
    phase = tau * 440 * 2 ** ((midi - 69) / 12) * t
    envelope = (1 - np.exp(-t * 250)) * np.exp(-t * 6 / duration)
    fm = 1.6 * np.exp(-t * 38) * np.sin(phase * 3.013)
    voice = np.sin(phase + fm) + .32 * np.sin(2.01 * phase) + .095 * np.sin(4.18 * phase)
    add(at, level * voice * envelope, pan)


def brush(at, duration, low, high, level, pan, swell=False):
    t = seconds(duration)
    signal = sosfilt(butter(2, [low, high], btype='bandpass', fs=rate, output='sos'), random.normal(size=len(t)))
    shape = np.sin(np.pi * t / duration) ** 3 if swell else np.exp(-6 * t / duration)
    add(at, level * shape * signal / signal.std(), pan)


def kick(at, weight):
    t = seconds(.37)
    phase = tau * (51 * t + 3.9 * (1 - np.exp(-32 * t)))
    add(at, weight * np.sin(phase) * np.exp(-14 * t))


# One two-second bar per harmony. The quarter-note beats also drive the camera cuts.
chords = [[38, 57, 62, 64, 66], [43, 59, 62, 66, 69],
          [40, 55, 59, 62, 66], [45, 57, 61, 64, 71]]
for bar in range(16):
    start = 2 * bar
    act = bar // 4
    chord = chords[bar % 4] if bar < 15 else chords[0]
    for note in chord[1:]:
        t = seconds(2.8)
        f = 440 * 2 ** ((note - 69) / 12)
        pad = np.sin(tau * f * t + .6 * np.sin(6 * t)) * np.sin(np.pi * t / 2.8) ** 2
        add(start, .032 * pad, random.uniform(-.65, .65))
    pattern = [[0, 3, 6, 10, 14], [0, 2, 4, 7, 8, 11, 13, 15],
               [0, 3, 4, 6, 8, 10, 11, 13, 14], [0, 4, 7, 10, 12]][act]
    for i, step in enumerate(pattern if bar < 15 else [0, 2, 4]):
        voice = chord[1 + (i * 3 + bar + step) % 4] + (12 if i % 3 else 0)
        mallet(start + step / 8, voice, .115 if step % 4 == 0 else .066, .52 * np.sin(step * 3.4 + bar))
    for step in [0, 3, 5] if bar < 15 else [0]:
        mallet(start + step / 4, chord[0] + (12 if step == 3 else 0), .21, 0, 1.67)
    if 0 < bar < 15:
        for beat in ([0, 2] if act != 1 else range(4)):
            kick(start + beat * .5, .24)
        for beat in [1, 3]:
            brush(start + beat * .5, .16, 940, 7100, .035, .25)
        for tick in range(4):
            brush(start + tick * .5 + .25, .062, 5100, 10800, .021, -.4)
for cut in [8, 16, 24]:
    brush(cut - .72, 1.38, 130, 3800, .056, -.24, True)
    kick(cut, .39)
    mallet(cut, 86, .09, .56, 2.3)
for at, pitch in [(28, 69), (28.25, 74), (28.5, 76), (29, 78), (30, 86)]:
    mallet(at, pitch, .115, .19, 2.5)
for delay, level in [(.1875, .137), (.375, .123), (.75, .09)]:
    n = round(delay * rate)
    track[n:] += level * track[:-n, ::-1]
t = seconds(32)
track *= (np.minimum(1, t / .028) * np.minimum(1, (32 - t) / 1.7))[:, None]
track *= .76 / np.max(np.abs(track))
with wave.open(sys.argv[1], 'wb') as output:
    output.setparams((2, 2, rate, 0, 'NONE', 'uncompressed'))
    output.writeframes((track * 32767).astype('<i2').tobytes())
