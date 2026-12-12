"""Nocturne in F. 80 BPM, with a half-bar pickup to the last cadence.
Every voice, including the impulse response, is synthesized here.
"""
import sys
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter, sosfilt, fftconvolve

fs = 48000
tau = 2 * np.pi
score = np.zeros((fs * 36, 2))
rng = np.random.default_rng(62026)


def clock(d):
    return np.arange(round(d * fs)) / fs


def hz(n):
    return 440 * 2 ** ((n - 69) / 12)


def write(at, x, pan=0):
    k = round(fs * at)
    buf = score[k:k + len(x)]
    buf += x[:len(buf), None] * np.sqrt([1 - pan, 1 + pan])


def air(t, lo, hi):
    filt = butter(2, (lo, hi), fs=fs, btype='bandpass', output='sos')
    sound = sosfilt(filt, rng.normal(size=len(t)))
    return sound / sound.std()


def harp(at, note, level, pan=0, felt=1):
    t = clock(3.6 * felt)
    phase = tau * hz(note) * t
    y = 0
    for h, amp in enumerate([1, .45, .18, .17, .075, .04], 1):
        p = phase * h * (1 + h * h * .000086)
        y += amp * (np.sin(p) + .63 * np.sin(p * 1.0029)) * np.exp(-t * (1.5 + .67*h) / felt)
    y += .029 * air(t, 800, 5800) * np.exp(-90*t)
    write(at, level * y * (1 - np.exp(-186*t)), pan)


def arco(at, note, length, level, pan):
    t = clock(length + .95)
    env = np.minimum(1, t / .59) * np.minimum(1, (length + .95 - t) / 1.08) ** 2
    env *= .77 - .23 * np.cos(tau*t/length)
    for offset in [-.065, .058]:
        rate, phase = rng.uniform(4.4, 5.2), rng.uniform(0, tau)
        p = tau * hz(note+offset) * t + .17*np.sin(tau*rate*t + phase)
        p += .37*np.sin(4*t + phase)
        signal = sum(weight * np.sin(h*p + phase*h)
                     for h, weight in enumerate([1, .46, .21, .14, .09, .048, .021], 1))
        write(at, signal * level * env, pan + 2*offset)


def pulse(at, n, vol):
    t = clock(2.9)
    phase = tau * hz(n) * t + 13*(1-np.exp(-27*t))
    sub = np.sin(phase) + .33*np.sin(phase*2.005)
    x = sub*np.exp(-2.16*t) + .17*air(t, 55, 205)*np.exp(-11*t)
    write(at, x * (1-np.exp(-132*t)) * vol)


def flutter(at, duration, direction, level, lo=190, hi=1200):
    t = clock(duration)
    env = np.sin(np.pi*t/duration)**3
    for side in [-1, 1]:
        # The high frequencies arrive a fraction later than the low rush.
        moving = .9 + direction * side * (t / duration - .5) * 1.54
        x = air(t, lo, hi) + .23 * air(t, 2400, 7900) * t / duration
        write(at, x * env * moving * level, side*.84)


# The voicings open out from two octaves in the cocoon to four in the meadow.
harmony = [
    (0, 38, [50, 57, 64, 65], .034),
    (3, 34, [53, 57, 60, 62], .051),
    (6, 33, [48, 53, 60, 67], .052),
    (9, 36, [48, 55, 62, 64], .068),
    (12, 38, [50, 57, 65, 69], .075),
    (15, 34, [50, 53, 60, 69], .072),
    (18, 29, [48, 57, 60, 67], .079),
    (21, 36, [48, 55, 62, 67], .052),
    (24, 31, [50, 53, 58, 69], .079),
    (25.5, 34, [53, 57, 62, 70], .089),
    (27, 36, [48, 55, 64, 70], .091),
    (28.5, 29, [48, 53, 57, 67, 72], .101),
    (31.5, 34, [50, 53, 60, 69], .039),
    (33, 29, [48, 53, 57, 67], .034),
]
for j, (at, bass, voices, level) in enumerate(harmony):
    duration = harmony[j+1][0] - at if j+1 < len(harmony) else 2
    arco(at, bass, duration, level * 1.53, 0)
    for i, n in enumerate(voices):
        arco(at, n, duration, level * .76, [-.53, .46, -.21, .62, -.34][i])
    pulse(at, bass, level * (5.4 if at in [9, 12, 24, 28.5] else 2.9))
    if 9 <= at < 28.5:
        for i in range(round(duration/.1875)):
            tone = voices[[0, 1, 3, 2, 1, 2, 3, 1][i % 8]]
            harp(at + i*.1875, tone + 12*(i % 3 == 1), level * (.51 if i % 2 else .72),
                 .68*np.sin(i*1.8), .45)
        for i in range(1, round(duration/.75)):
            pulse(at + i*.75, bass+12, .14 if i == 2 else .089)

# Two rising fourths, answered in the upper register after the chrysalis opens.
for at, notes, amp in [
    (.16, [69, 74, 76, 77], .139),
    (3.15, [72, 77, 81, 79], .14),
    (6, [69, 72, 76, 77], .141),
    (9, [76, 79, 74, 72], .145),
    (12, [81, 86, 88, 89], .127),
    (15, [84, 89, 93, 91], .112),
    (18, [81, 84, 88, 89], .12),
    (21, [86, 84, 79, 76], .14),
    (24, [77, 82, 86, 89], .15),
    (27, [79, 84, 88, 89], .16),
    (31.5, [77, 81, 84, 89], .085),
]:
    for j, (note, gap) in enumerate(zip(notes, [0, .75, 1.125, 1.5])):
        harp(at+gap, note, amp*(.69 if j in (1, 2) else 1), -.37+j*.19)
        if j == 0 or j == 3:
            harp(at+gap+.013, note-12, amp*.63, .31)

for at, length, db in [(2.55, 3.45, .038), (6.9, 3.4, .022), (10.8, 2.7, .042),
                       (20.2, 3, .032), (23, 4, .041), (26.9, 3, .046), (30.2, 3.5, .051)]:
    flutter(at, length, 1, db)
for i in range(12):
    flutter(12.69 + i*.789, .63, (-1)**i, .022, 410, 1870)
for at, gain in [(4.5, .43), (12.1, .25), (25.5, .41), (28.5, .57), (31.5, .22)]:
    pulse(at, 29, gain)
    for j, n in enumerate([77, 81, 84, 89, 91, 93, 96]):
        harp(at+.054*j, n, gain*.14, .75*np.cos(j*2), .72)

# A diffuse stereo tail with sparse early reflections.
for ch in range(2):
    t = clock(3.65)
    response = air(t, 115, 5200)*np.exp(-2.48*t)*np.minimum(1, 28*t)
    response /= np.linalg.norm(response)
    for delay in [.043, .079, .116, .182, .238]:
        response[int(fs*(delay+rng.uniform(0, .006)))] += .19
    score[:, ch] += fftconvolve(score[:, ch], response, mode='full')[:len(score)]*.51

score = sosfilt(butter(2, 28, btype='highpass', fs=fs, output='sos'), score, axis=0)
score *= np.minimum(1, np.arange(len(score))[:, None]/(fs*.11))
score *= np.minimum(1, np.arange(len(score))[::-1, None]/(fs*1.76))**1.6
score = .74*np.tanh(score*1.37)
wavfile.write(sys.argv[1], fs, (score*32767).astype(np.int16))
