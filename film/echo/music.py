"""Resonance / Side B. Original electric piano, fretless bass and glass choir.
22 measures in 4/4 at 120 BPM. Synthesis only, including the sleeve and stylus.
"""
import sys
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter, sosfilt, fftconvolve

fs = 48000
rng = np.random.default_rng(220026)
tau = np.pi * 2
bus = np.zeros((fs*44, 2))
wet = np.zeros_like(bus)


def clock(duration):
    return np.arange(round(fs*duration))/fs


def put(at, values, pan=0, send=.16):
    i = round(at*fs)
    a = bus[i:i+len(values)]
    stereo = values[:len(a), None]*np.sqrt([1-pan, 1+pan])
    a += stereo
    wet[i:i+len(a)] += send*stereo


def band(t, lo, hi):
    sos = butter(2, (lo, hi), btype="bandpass", fs=fs, output="sos")
    a = sosfilt(sos, rng.standard_normal(len(t)))
    return a/a.std()


def freq(n):
    return 440 * 2**((n-69)/12)


def ep(at, n, gain, pan=0, decay=.63):
    # FM tine and its gently detuned pickup, with a short felt transient.
    t = clock(decay*4)
    p = tau*t*freq(n)+.036*np.sin(31*t)
    y = np.sin(p+.91*np.exp(-11*t)*np.sin(3.009*p))
    y += .41*np.sin(.997*p)+.255*np.sin(2.004*p)*np.exp(-3.3*t)
    y += .29*np.cos(p*6.91)*np.exp(-33*t)
    put(at, gain*y*np.exp(-t/decay)*(1-np.exp(-515*t)), pan, .38)


def horizon(at, n, duration, gain, pan):
    t = clock(duration+1.07)
    env = np.minimum(1, t/.62) * np.clip((duration+1.07-t)/1.18, 0, 1)
    for d in [-1, 1]:
        p = tau*freq(n+d*.058)*t+d*.22*np.sin(18.8*t)
        y = np.sin(p)+.36*np.sin(2*p)+.23*np.sin(3*p+.37)+.11*np.sin(4*p)
        put(at, y*gain*env*(.8-.17*np.cos(tau*t*.5)), pan+d*.26, .57)


def bass(at, n, length, gain, slide=0):
    t = clock(length+.107)
    p = freq(n)*tau*t+slide*(1-np.exp(-23*t))+.061*np.sin(31*t)
    y = np.sin(p+.83*np.sin(p)*np.exp(-7*t))+.27*np.sin(2*p)+.11*np.sin(3*p)
    put(at, gain*y*(1-np.exp(-159*t))*np.exp(-1.45*t)*np.minimum(1,(length+.107-t)/.115)**2, 0, .025)


def lead(at, n, length, gain, pan=.075):
    # A slow portamento with a soft octave, answering the brighter tines.
    t = clock(length+.24)
    p = freq(n)*tau*t-3.2*(1-np.exp(-21*t))+.39*np.sin(30*t)*np.minimum(1,t*2.2)
    y = np.sin(p+.19*np.sin(2*p))+.22*np.sin(p*2.001)+.21*np.sin(.9955*p)
    env = (1-np.exp(-34*t))*np.minimum(1,(length+.24-t)/.32)**2
    put(at, gain*y*env, pan, .46)
    put(at+.375, gain*y*env*.184, -.52, .7)


def beat(at, kind, gain):
    t = clock(.52)
    if kind == 'K':
        y = np.sin(49*t*tau+21*(1-np.exp(-47*t))) * np.exp(-9.2*t)
        y += band(t, 400, 3100)*.091*np.exp(-160*t)
    elif kind == 'S':
        y = .57*band(t, 1350, 7150)*np.exp(-22*t)
        y += np.sin(203*t*tau+3*(1-np.exp(-71*t)))*np.exp(-33*t)
    else:
        y = band(t, 6230, 13310)*np.exp(-t*(21 if kind == 'O' else 69))
    put(at, y*gain*(1-np.exp(-1300*t)), .28 if kind in 'OH' else 0, .15 if kind == 'S' else .04)


def sweep(at, length, gain, pan):
    t = clock(length)
    f = t/length
    y = band(t, 430, 3100)*.49+band(t, 63, 256)
    put(at, gain*y*np.sin(np.pi*f)**2, pan, .46)


# Sleeve scuff, motor, contact, and the sparse noise of an unmodulated groove.
sweep(.12, 1.48, .075, -.45)
sweep(1.22, 1.14, .033, .27)
ep(.21, 69, .088, -.27, .87)
ep(.96, 76, .065, .36, 1)
ep(1.71, 78, .08, .07, 1.1)
beat(3.33, 'S', .095)
bass(3.34, 34, .26, .21, 13)
for _ in range(201):
    x = clock(.013)
    put(rng.uniform(3.33, 5.68), rng.normal(size=x.size)*np.exp(-890*x)*rng.uniform(.005, .051), rng.uniform(-.65, .65))

# Dmaj9, C#m7, Bm9, Amaj9 and E13 colours, with a half-time middle section.
chords = [
    (38, [57, 61, 64, 66]), (37, [56, 59, 61, 64]),
    (35, [54, 57, 61, 62]), (33, [52, 56, 59, 61]),
    (38, [54, 57, 61, 64]), (37, [56, 59, 61, 64]),
    (35, [54, 57, 61, 62]), (40, [56, 59, 62, 66]),
    (38, [57, 61, 64, 66]), (40, [56, 59, 62, 66]),
    (30, [57, 61, 64, 66]), (38, [54, 57, 61, 64]),
    (33, [56, 59, 61, 64]), (40, [54, 56, 59, 64]),
    (38, [57, 61, 64, 66]), (37, [56, 59, 61, 64]),
    (35, [54, 57, 61, 62]), (40, [56, 59, 62, 66]),
    (33, [52, 56, 59, 61]), (33, [52, 56, 59, 64]),
]
for bar, (root, voicing) in enumerate(chords):
    at = 4+bar*2
    groove = 1 <= bar < 10 or 13 <= bar < 17
    for j, n in enumerate(voicing):
        ep(at+j*.021, n, .066, -.43+j*.25, .62 if groove else 1.07)
        horizon(at-.28, n+(12 if j % 2 and bar >= 10 else 0), 1.81,
                .0155 if groove else .0205, -.48+j*.29)
    if bar < 19:
        bass(at, root, .59 if groove else 1.68, .225, -3.8)
    if groove:
        for lag, offset in [(.76, 7), (1.026, 12), (1.52, 0)]:
            bass(at+lag, root+offset, .222, .162, 2.9)
        for lag in [0, .753, 1.249]:
            beat(at+lag, 'K', .342)
        for lag in [.515, 1.515]:
            beat(at+lag, 'S', .139)
        for i in range(8):
            beat(at+i*.25+(i%2)*.016, 'O' if i == 7 else 'H', .022+(i%2)*.019)
        for j in range(3):
            ep(at+1.372+.017*j, voicing[j+1], .047, .33, .25)
    if 2 <= bar < 18:
        for k in range(8):
            pitch = voicing[[0, 2, 1, 3, 2, 1, 0, 3][k]]+12
            ep(at+k*.25, pitch, .029 if bar < 10 else .038, .56*(-1)**k, .27)

motif = [(0, 73, .52), (.75, 71, .19), (1, 69, .31), (1.5, 76, .82),
         (2.5, 73, .38), (3, 68, .65), (4, 66, .64), (4.75, 69, .21),
         (5, 73, .29), (5.5, 71, .78), (6.49, 68, .38), (7, 64, .72)]
for i, (lag, n, duration) in enumerate(motif):
    ep(4+lag, n, .109, -.18)
    lead(12+lag, n, duration, .087)
    lead(28+lag, n+(12 if i in (3, 5, 6) else 0), duration, .089)
    ep(28.013+lag, n-12, .10, -.22)
for lag, n, d in [(20, 69, .58), (20.75, 71, .24), (21, 73, .83), (22, 76, 1.53),
                  (24, 78, 1.59), (26, 76, 1.07), (27.25, 73, .59),
                  (36, 66, .57), (36.75, 69, .22), (37, 73, .65), (38, 71, 1.24),
                  (40, 69, 1.61)]:
    lead(lag, n, d, .09)
for i, n in enumerate([57, 61, 64, 68, 71, 76, 81]):
    ep(40+i*.238, n, .1, -.5+.155*i, .88)
for onset in [3.44, 9.21, 13.14, 19.41, 23.32, 27.2, 33.37, 37.57]:
    sweep(onset, 1.3, .033, np.sin(onset)*.46)

reverb_t = clock(2.78)
for channel in range(2):
    ir = band(reverb_t, 180, 6100)*np.exp(-2.63*reverb_t)*(1-np.exp(-52*reverb_t))
    ir /= np.linalg.norm(ir)
    bus[:, channel] += fftconvolve(wet[:, channel], ir)[:len(bus)]*.76
track = clock(44)
bus *= (np.minimum(1, track*3)*np.clip((44-track)/2.12, 0, 1)**1.84)[:, None]
dynamics = np.interp(track, [0, 3.32, 6, 14, 20, 24, 25, 30, 36, 41, 44],
                     [.93, .93, .78, 1, 1, .62, .63, 1, 1.07, .86, .86])
master = np.tanh(bus*1.86*dynamics[:, None])*.815
wavfile.write(sys.argv[1], fs, np.round(master*32767).astype('<i2'))
