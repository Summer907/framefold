"""青岚. A pentatonic string motif moves from the river to the sky and back."""
import sys
import wave
import numpy as np
from scipy.signal import butter, fftconvolve, sosfilt

rate = 48000
tau = 2 * np.pi
rng = np.random.default_rng(202612)
mix = np.zeros((36 * rate, 2))


def clock(seconds):
    return np.arange(round(seconds * rate)) / rate


def sound(start, signal, pan=0):
    pos = round(start * rate)
    region = mix[pos:pos + len(signal)]
    region += signal[:len(region), None] * np.sqrt([1 - pan, 1 + pan])


def hz(pitch):
    return 440 * 2 ** ((pitch - 69) / 12)


def air(t, lo, hi):
    band = butter(3, [lo, hi], fs=rate, output='sos', btype='bandpass')
    noise = sosfilt(band, rng.normal(size=len(t)))
    return noise / noise.std()


def pluck(start, pitch, vol, pan=0):
    t = clock(3.7)
    # A small inharmonic stretch, and two nearly coincident strings.
    phase = tau * hz(pitch) * (t + .00026 * (1 - np.exp(-33 * t)))
    body = np.zeros_like(t)
    for k, amp in enumerate([1, .49, .32, .09, .22, .09, .036, .038], 1):
        a = phase * k * (1 + .00011 * k * k)
        body += amp * np.exp(-(1.42 + k * .38) * t) * (np.sin(a) + .38 * np.sin(a * 1.002))
    touch = air(t, 1400, 5900) * .19 * np.exp(-83 * t)
    sound(start, (body + touch) * vol * (1 - np.exp(-870 * t)), pan)


def flute(start, pitch, length, level):
    t = clock(length)
    f = hz(pitch)
    breath = np.minimum(1, t * 11) * np.minimum(1, (length - t) * 6)
    phase = tau * f * (t + .00013 * np.sin(5.5 * tau * t) + .00085 * np.exp(-24 * t))
    voice = np.sin(phase) + .18 * np.sin(2 * phase) + .094 * np.sin(3 * phase)
    sound(start, level * breath * (voice + .045 * air(t, 590, 5500)), .14)


def string(start, pitch, length, vol):
    t = clock(length)
    phase = tau * hz(pitch) * t
    notes = np.sin(phase) + .37 * np.sin(phase * 2.002) + .23 * np.sin(phase * 2.998)
    bow = np.sin(np.pi * t / length) ** 1.38
    sound(start, notes * vol * bow, rng.uniform(-.68, .68))


def drum(at, amp):
    t = clock(2.1)
    phi = tau * (46 * t + 3.2 * (1 - np.exp(-26 * t)))
    sound(at, amp * (np.sin(phi) + .37 * np.sin(phi * 1.53)) * np.exp(-4.8 * t))


# A low drum marks the iris opening, ascent and the instant of moonlight.
for start, vol in [(0, .21), (1.5, .32), (7.5, .15), (13.5, .31), (15, .22),
                   (18, .27), (19.5, .16), (21, .24), (22.5, .17), (24.7, .35)]:
    drum(start, vol)
for start, length, amount in [(.05, 2.4, .064), (3.3, 3, .034), (8.1, 2.9, .027),
                              (10, 5.7, .073), (14, 6, .038), (20.5, 6, .069),
                              (27, 8.9, .017)]:
    t = clock(length)
    swoop = np.sin(np.pi * t / length) ** 3
    for side in [-.64, .64]:
        sound(start, air(t, 140, 1800) * amount * swoop, side)

chords = [(38, 45, 57, 64, 66), (35, 42, 54, 59, 62), (31, 43, 55, 59, 62),
          (33, 45, 57, 62, 64), (35, 42, 54, 62, 66), (31, 43, 55, 62, 69),
          (38, 45, 57, 64, 66), (33, 45, 57, 62, 69), (38, 45, 54, 62, 69),
          (31, 43, 55, 59, 62), (38, 45, 54, 62, 69)]
for bar, chord in enumerate(chords):
    start = 3 * bar
    for k, pitch in enumerate(chord):
        string(start, pitch, 5.3, (.086 if k < 2 else .04) * (1.3 if 4 <= bar <= 7 else .78))
    pattern = [0, 1, 3, 4, 2, 3, 1, 2] if 4 <= bar <= 7 else [0, 2, 3, 1]
    for i, index in enumerate(pattern):
        pluck(start + i * 3 / len(pattern), chord[index] + 12, .078 if i else .118, .46 * (-1)**i)

for i, pitch in enumerate([57, 62, 64, 66, 69, 74, 76, 78, 81]):
    pluck(.55 + .098 * i, pitch, .062, -.58 + i * .12)
for at, pitch, length in [(2.1, 69, 1.34), (3.51, 66, .63), (4.15, 64, .56),
                          (4.68, 62, 1.43), (6.23, 59, .82), (7.13, 62, 1.58),
                          (9, 64, 1.16), (10.18, 69, .82), (11, 71, 1.29),
                          (13.48, 74, 2.12), (15.82, 71, .88), (16.75, 69, 1.4),
                          (18.12, 66, .88), (19.16, 69, 1.62), (20.9, 74, 2.4)]:
    flute(at, pitch, length, .105)
for at, note in [(24.9, 81), (26.3, 78), (27.7, 74), (29.22, 69), (31.4, 62), (32, 74)]:
    pluck(at, note, .135, -.25)

# Stereo diffuse tails, dry attacks retained for projector-room speakers.
t = clock(3.2)
for channel in range(2):
    room = air(t, 84, 5500) * np.exp(-2.25 * t) * np.minimum(1, t * 26)
    room /= np.linalg.norm(room)
    mix[:, channel] += .41 * fftconvolve(mix[:, channel], room)[:len(mix)]
mix *= np.clip((36 - clock(36)) / 3.2, 0, 1)[:, None]
mix = np.tanh(1.28 * mix)
mix *= .74 / np.max(np.abs(mix))
with wave.open(sys.argv[1], 'wb') as out:
    out.setnchannels(2)
    out.setframerate(rate)
    out.setsampwidth(2)
    out.writeframes(np.round(32767 * mix).astype('<i2').tobytes())
