"""Exposure. A four-note glass pulse at 120 BPM opens into a wide stereo chord."""
import sys
import wave
import numpy as np
from scipy.signal import butter, fftconvolve, sosfilt

rate = 48000
tau = 2 * np.pi
rng = np.random.default_rng(202701)
mix = np.zeros((36 * rate, 2))


def clock(length):
    return np.arange(round(rate * length)) / rate


def sound(start, signal, pan=0):
    pos = round(start * rate)
    region = mix[pos:pos + len(signal)]
    region += signal[:len(region), None] * np.sqrt([1 - pan, 1 + pan])


def hz(pitch):
    return 440 * 2 ** ((pitch - 69) / 12)


def band(t, lo, hi):
    sos = butter(2, [lo, hi], fs=rate, btype='bandpass', output='sos')
    x = sosfilt(sos, rng.normal(size=len(t)))
    return x / x.std()


def lead(at, note, vol, pos):
    t = clock(1.85)
    phase = hz(note) * tau * t
    fm = 1.76 * np.sin(phase * 2.006) * np.exp(-18 * t)
    x = np.sin(phase + fm) + .28 * np.sin(phase * 2.007) + .13 * np.sin(phase * 4.994)
    x *= vol * np.exp(-4.15 * t) * np.minimum(t * 320, 1)
    sound(at, x, pos)
    sound(at + .375, x * .26, -pos)
    sound(at + .75, x * .095, pos)


def pad(at, note, length, vol):
    t = clock(length)
    phase = tau * hz(note) * t
    level = np.minimum(1, t * 1.9) * np.minimum(1, (length - t) * .75)
    for pan in [-.69, .69]:
        x = phase * (1 + pan * .003)
        voice = np.sin(x) + .29 * np.sin(2 * x + np.sin(t * 3)) + .15 * np.sin(3 * x)
        sound(at, voice * vol * level, pan)


def impact(at, vol, pitch=44):
    t = clock(1.7)
    phase = tau * (pitch * t + 3.7 * (1 - np.exp(-35 * t)))
    kick = .86 * np.sin(phase) + .32 * np.sin(phase * 2)
    sound(at, vol * (kick * np.exp(-5.9 * t) + band(t, 700, 5200) * .085 * np.exp(-129 * t)))


for at in [0, .86, 4, 8, 12, 16, 26, 29.5, 32.5]:
    impact(at, .42)
for at, width in [(.85, .7), (4, 1.3), (8, 1.9), (12, 1), (16, 2.1),
                  (22.5, 1.5), (26, 1.9), (29.5, 1.57), (32.5, .86)]:
    t = clock(2 * width)
    for pan in [-.78, .78]:
        rise = np.sin(np.pi * t / (2 * width)) ** 4
        sound(at - width, rise * (.037 * band(t, 130, 2900) + .096 * np.sin(tau * (42 * t + 22 * t**2))), pan)

# Each camera pass picks up another octave of the pattern.
chords = [(38, 45, 53, 60), (34, 41, 53, 57), (29, 41, 48, 55), (36, 43, 52, 55)]
for bar, index in enumerate([0, 0, 1, 3, 0, 1, 2, 3, 0, 1, 2, 3, 3, 1, 2, 3]):
    at = bar * 2
    chord = chords[index]
    for i, note in enumerate(chord):
        pad(at, note, 3.55, .052 if i < 2 else .024)
    speed = 16 if 8 <= bar <= 12 else 8
    for i in range(speed):
        offset = i * 2 / speed
        note = chord[[0, 2, 1, 3, 1, 2, 3, 2][i % 8]]
        lead(at + offset, note + (24 if i % 4 == 0 else 12),
             (.069 if speed == 8 else .053) * (1.25 if i % 4 == 0 else 1), .58 * (-1)**i)
    if 4 <= bar <= 12:
        for k in range(4):
            if k or at not in [8, 12, 16]:
                impact(at + k * .5, .237 if speed == 16 else .128, 49)
            t = clock(.16)
            sound(at + .25 + k * .5, band(t, 3500, 9100) * .021 * np.exp(-34 * t), .37 * (-1)**k)

for i, note in enumerate([50, 57, 62, 66, 69, 76]):
    pad(32.31 + .04 * i, note - 12, 3.7, .044)
    lead(32.5 + .121 * i, note, .133, .19 * (i - 2.5))
t = clock(2.4)
for channel in range(2):
    impulse = band(t, 260, 6300) * np.exp(-2.38 * t) * np.minimum(1, t * 23)
    impulse /= np.linalg.norm(impulse)
    mix[:, channel] += .37 * fftconvolve(mix[:, channel], impulse)[:len(mix)]
mix *= np.clip((36 - clock(36)) / 1.7, 0, 1)[:, None]
mix = np.tanh(mix * 1.41)
mix *= .77 / np.max(np.abs(mix))
with wave.open(sys.argv[1], 'wb') as output:
    output.setnchannels(2)
    output.setframerate(rate)
    output.setsampwidth(2)
    output.writeframes(np.round(32767 * mix).astype('<i2').tobytes())
