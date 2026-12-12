"""A short original score for the descent, encounter and return. No samples."""
import sys
import wave
import numpy as np
from scipy.signal import butter, sosfilt

rate = 48000
tau = 2 * np.pi
length = 32
mix = np.zeros((rate * length, 2))
rng = np.random.default_rng(2026)


def stem(at, signal, pan=0.0):
    start = round(at * rate)
    part = mix[start:start + len(signal)]
    part += signal[:len(part), None] * np.sqrt([1 - pan, 1 + pan])


def timeline(seconds):
    return np.arange(round(seconds * rate)) / rate


def note(at, midi, sustain, gain, bell=False, pan=0.0):
    t = timeline(sustain)
    f = 440 * 2 ** ((midi - 69) / 12)
    attack = .018 if bell else min(1.8, sustain * .33)
    envelope = (1 - np.exp(-t / attack)) ** 2
    envelope *= np.exp(-t * (5 if bell else 1.6) / sustain)
    envelope *= np.minimum(1, (sustain - t) / 1.25) ** 2
    for detune, position in [(-.0016, -.45), (.0016, .45)]:
        phase = tau * f * t * (1 + detune) + .19 * np.sin(2.15 * t)
        voice = np.sin(phase) + .18 * np.sin(2 * phase + .7) + .07 * np.sin(3 * phase)
        if bell:
            voice += .26 * np.sin(2.006 * phase) + .12 * np.sin(4.17 * phase) * np.exp(-t * 3)
        stem(at, gain * voice * envelope, pan + position)


for at, chord in [
    (0, [38, 45, 52, 57, 64]), (5, [34, 41, 48, 53, 62]),
    (9, [31, 38, 50, 57, 58]), (13, [34, 41, 53, 60, 65]),
    (17.4, [36, 43, 52, 55, 62]), (21, [33, 45, 52, 59, 64]),
    (24.8, [38, 45, 52, 57, 61, 66])
]:
    for i, pitch in enumerate(chord):
        note(at + .115 * i, pitch, 8, .105 if i < 2 else .046)

for i, (at, midi) in enumerate([
    (.45, 81), (2, 76), (3.55, 74), (5.6, 69), (9.8, 62), (12.6, 69),
    (14, 76), (15.5, 77), (17.3, 81), (18.8, 84), (20.2, 79),
    (22.5, 76), (23, 81), (23.5, 83), (24, 88), (25.2, 85), (27, 81), (28.4, 74)
]):
    note(at, midi, 4.8, .069, True, .31 * np.sin(i * 2.1))

# Filtered air at the surface, descending glissando as the silhouette enters.
for at, duration, lo, hi, amount in [
    (0, 7.9, 180, 3400, .027), (4.6, 4.9, 52, 540, .055),
    (8., 5.9, 48, 180, .042), (17., 9., 80, 2300, .045), (23., 8.5, 90, 4200, .033)
]:
    t = timeline(duration)
    for pan in [-.88, .88]:
        air = sosfilt(butter(3, [lo, hi], fs=rate, btype='bandpass', output='sos'), rng.normal(size=len(t)))
        stem(at, amount * np.sin(np.pi * t / duration) ** 3 * air / air.std(), pan)
for at, freq in [(6.35, 97), (10.1, 147), (19.6, 110), (24.8, 73.4)]:
    t = timeline(4)
    phase = tau * freq * (t * .62 + .42 * (1 - np.exp(-t))) + .2 * np.sin(13 * t)
    stem(at, .105 * np.sin(phase) * np.sin(t * np.pi / 4) ** 2)

for delay, gain in [(.21, .23), (.36, .18), (.57, .16), (.89, .10)]:
    n = round(delay * rate)
    mix[n:] += gain * mix[:-n, ::-1]
t = timeline(length)
mix *= (np.minimum(1, t / .45) * np.minimum(1, (length - t) / 1.75))[:, None]
mix = .74 * mix / np.max(np.abs(mix))
# The three-second fold precedes the ocean shots.
intro = timeline(3)
rush = np.zeros((len(intro),2))
for channel in range(2):
    wavelet = rng.normal(size=len(intro))
    sweep = sosfilt(butter(3, [70, 1800], fs=rate, btype="bandpass", output="sos"), wavelet)
    impact = np.sin(tau * (49 * intro + 14 * (1 - np.exp(-5 * intro))))
    rush[:,channel] = (.075 * sweep / sweep.std() + .19 * impact) * np.sin(np.pi * (intro/3) ** .7) ** 3
mix = np.vstack((rush, mix))
with wave.open(sys.argv[1], 'wb') as audio:
    audio.setparams((2, 2, rate, 0, 'NONE', 'uncompressed'))
    audio.writeframes((mix * 32767).astype('<i2').tobytes())
