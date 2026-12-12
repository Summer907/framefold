"""Parallax, in D. Stereo studio for the 40-second flight.
At 120 BPM a bar is two seconds. The bass falls a semitone under the eclipse,
then turns under a sustained A, pivoting back into D for the homecoming.
"""
import sys
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter, sosfilt, fftconvolve

fs = 48000
tau = 2 * np.pi
score = np.zeros((fs * 40, 2))
rng = np.random.default_rng(631)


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


def choir(at, note, length, gain, pan, brilliance=1):
    t = clock(length + 1.25)
    a = np.minimum(t / .86, 1) * np.clip((length + 1.25 - t) / 1.51, 0, 1)**2
    a *= .62 - .38 * np.cos(tau*t/(length+.83))
    for voice in [-.045, .026, .053]:
        offset = rng.random()*tau
        phase = tau*hz(note+voice)*t + .089*np.sin(tau*(4.7+voice)*t+offset)
        phase -= .42*np.sin(2*t+offset)
        # Gradually open the upper partials as the voices swell.
        wave = np.sin(phase + offset)
        for k, weight in enumerate([.54, .32, .21, .15, .09, .07], 2):
            wave += np.sin(k*phase+offset*k) * weight * a**(k*.45) * brilliance
        write(at, wave*a*gain*.58, pan+voice*4)


def glass(at, note, length, gain, pan):
    t = clock(length)
    p = tau*hz(note)*t
    env = (1-np.exp(-280*t))*np.exp(-6*t/length)
    fm = 1.65*np.sin(2*p)*np.exp(-23*t)
    wave = np.sin(p+fm) + .49*np.sin(p*1.003+fm)
    wave += (.23*np.sin(2*p)+.085*np.sin(p*4.031))*np.exp(-4*t)
    write(at, env*wave*gain, pan)


def impact(at, note, gain):
    t = clock(3)
    p = tau*hz(note)*t + 19*(1-np.exp(-34*t))
    wave = (np.sin(p)+.33*np.sin(2*p)+.15*np.sin(3*p))*np.exp(-2.16*t)
    wave += (.37*air(t, 64, 340)+.086*air(t, 1100, 6400))*np.exp(-10*t)
    write(at, wave*(1-np.exp(-320*t))*gain)


def wind(at, dur, gain, lo, hi):
    t = clock(dur)
    for side in [-1, 1]:
        shape = np.sin(np.pi*t/dur)**2
        shape *= 1+side*.58*np.sin(tau*t/dur)
        write(at, shape*air(t, lo, hi)*gain, side*.85)


# Each event defines a bass pedal and the upper voices, low to high.
bars = [
    (0, 26, [50, 57, 64, 69], .041),
    (4, 23, [50, 54, 61, 69], .068),
    (8, 31, [50, 57, 59, 66], .092),
    (12, 33, [52, 57, 62, 69], .079),
    (16, 22, [46, 53, 57, 62], .089),
    (20, 24, [48, 55, 62, 64], .11),
    (24, 33, [49, 52, 57, 64], .084),
    (26, 33, [52, 57, 61, 67], .074),
    (28, 31, [50, 55, 59, 66], .122),
    (30, 33, [52, 57, 61, 69], .106),
    (32, 35, [50, 54, 61, 69], .108),
    (34, 31, [50, 55, 59, 66], .091),
    (36, 26, [50, 54, 64, 69], .058),
]
for i, (at, root, chord, gain) in enumerate(bars):
    length = (bars[i+1][0] if i+1 < len(bars) else 39) - at
    choir(at, root, length, gain*1.92, 0)
    choir(at, root+12, length, gain*1.13, -.06)
    for j, note in enumerate(chord):
        choir(at+.034*j, note, length, gain, -.52+.36*j, 1.23 if at >= 16 else .72)
    if at >= 4 and at < 36:
        impact(at, root, .61 if at in (8, 16, 28) else .36)
    if 4 <= at < 36:
        for j in range(4*length):
            n = chord[[0, 2, 1, 3, 2, 1, 0, 2][j%8]]
            glass(at+j*.25, n+12, 1.24, gain*(.59 if j%2 else .92), .64*np.cos(j*.91))
    if 8 <= at < 28:
        for j in range(2*length):
            glass(at+.5*j, root+12, .79, gain*1.35, .09*(-1)**j)

# Leap of a fifth, resolving by steps. The last phrase dissolves in harmonics.
for start, phrase, level in [
    (1, [69, 76, 74, 69], .083), (5, [66, 73, 71, 69], .092),
    (9, [71, 78, 76, 74], .119), (13, [69, 76, 74, 73], .096),
    (17, [65, 72, 70, 69], .087), (21, [67, 74, 72, 76], .115),
    (28, [71, 78, 76, 81], .143), (32, [74, 81, 78, 76], .125),
    (36, [74, 81, 88, 86], .072),
]:
    for j, (note, delta) in enumerate(zip(phrase, [0, .75, 1.5, 2])):
        glass(start+delta, note, 3.49, level, -.27+.19*j)
        glass(start+delta+.017, note-12, 2.37, level*.76, .32)

for j in range(30):
    impact(18+j*.25, 34 if j < 8 else 36 if j < 24 else 33,
           .08*(1+j/25)*(.38 if j%2 else 1))
for at, length, gain in [(0,5,.023), (4,6,.036), (13,4.7,.061), (18,6,.037),
                         (23,5,.078), (27,4,.049), (31,6,.029)]:
    wind(at, length, gain, 51, 320)
    wind(at+.32, length, gain*.31, 950, 6900)
for j in range(20):
    glass(26+j*.1, [45,52,57,61,64][j%5]+(j//5)*12, .78, .056, .6*np.sin(j))

for ch in range(2):
    t = clock(4.3)
    ir = air(t, 172, 5900)*np.exp(-1.94*t)*np.minimum(1, 30*t)
    ir /= np.linalg.norm(ir)
    for delay in [.064, .121, .247, .375, .512]:
        ir[int(fs*(delay+rng.uniform(0, .006)))] += .17
    score[:, ch] += fftconvolve(score[:, ch], ir, mode='full')[:len(score)]*.52

score = sosfilt(butter(2, 28, btype='highpass', fs=fs, output='sos'), score, axis=0)
score *= np.minimum(1, np.arange(len(score))[:, None]/(fs*.45))
score *= np.minimum(1, np.arange(len(score))[::-1, None]/(fs*2.48))**1.6
score = .79*np.tanh(score*1.16)
wavfile.write(sys.argv[1], fs, (score*32767).astype(np.int16))
