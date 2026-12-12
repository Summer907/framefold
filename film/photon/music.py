"""Copper flight. Sixteen bars, 96 BPM. All sources are oscillators or noise.
Run with the destination WAV path. The stereo master is exactly 40 seconds.
"""
import sys
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter, sosfilt, fftconvolve

fs = 48000
tau = np.pi * 2
beat = .625
rng = np.random.default_rng(141414)
mix = np.zeros((40*fs, 2))


def tone(n):
    return 440 * 2 ** ((n - 69) / 12)


def time(length):
    return np.arange(round(fs*length)) / fs


def layer(start, signal, pan=0):
    k = round(start*fs)
    track = mix[k:k+len(signal)]
    track += signal[:len(track), None] * np.sqrt([1-pan, 1+pan])


def noise(t, low, high):
    y = sosfilt(butter(2, (low, high), btype='bandpass', fs=fs, output='sos'),
                rng.standard_normal(len(t)))
    return y / y.std()


def bell(at, note, gain, pan, decay=1):
    # A ceramic strike followed by the inharmonic tail of thin metal.
    t = time(2.9*decay)
    p = tau*t*tone(note)
    sound = 0
    for ratio, volume, damp in [(1, .83, 1.8), (2.006, .47, 2.93),
                                (3.91, .24, 4.05), (5.38, .12, 11), (7.9, .065, 19)]:
        sound += np.sin(p*ratio) * volume * np.exp(-t*damp/decay)
    sound += .28*np.sin(p*.998) * np.exp(-t*1.9/decay)
    layer(at, sound*gain*(1-np.exp(-720*t)), pan)


def bowed(at, note, duration, gain, pan):
    t = time(duration+1.1)
    swell = np.minimum(t/.62, 1) * np.clip((duration+1.1-t)/1.35, 0, 1)**2
    swell *= .65-.35*np.cos(tau*t/(duration+.43))
    for j, offset in enumerate([-.043, .027, .068]):
        x = rng.uniform(0, tau)
        p = tau*t*tone(note+offset)+x
        p += .13*np.sin(tau*t*(4.34+.31*j)+x)+.29*np.cos(5*t+x)
        y = sum(a*np.sin(k*p) for k, a in enumerate([1,.51,.26,.16,.11,.075],1))
        layer(at, y*gain*.58*swell, pan+.17*(j-1))


def flute(at, note, length, gain, bend=1):
    # An airy solo over the two wing strokes. A short upward scoop leads the note.
    t = time(length+.22)
    a = (1-np.exp(-41*t))*np.minimum(1, (length+.22-t)/.29)**2
    a *= .9+.08*np.sin(29*t)
    pitch = note - bend*np.exp(-32*t)+.121*np.sin(tau*5.18*t)*np.minimum(1,t*2.5)
    p = tau*np.cumsum(tone(pitch))/fs
    signal = np.sin(p)+.26*np.sin(2*p+.44)+.09*np.sin(3*p)+.06*np.sin(5*p)
    signal += noise(t, 1480, 6500)*(.03+.09*np.exp(-23*t))
    layer(at, signal*gain*a, .115)


def drum(at, n, gain):
    t = time(2.1)
    p = tone(n)*tau*t + 21*(1-np.exp(-35*t))
    sub = (np.sin(p)+.54*np.sin(p*1.499)+.28*np.sin(2.01*p))*np.exp(-3*t)
    transient = (.48*noise(t, 75, 400)+.11*noise(t, 670, 2750))*np.exp(-19*t)
    layer(at, (sub+transient)*gain*(1-np.exp(-210*t)))


def air(at, duration, gain, direction=1):
    t = time(duration)
    for side in [-1, 1]:
        rush = noise(t, 46, 310)+.34*noise(t, 380, 1390)+.11*noise(t, 2700, 7100)
        a = np.sin(np.pi*t/duration)**3*(1+direction*side*(2*t/duration-1))
        layer(at, gain*rush*a, .82*side)


# E minor, opening into G major just as the bird clears the wafer.
bars = [
    (28, [47,54,59,67], .036), (28, [47,55,59,66], .046),
    (24, [48,55,59,64], .052), (26, [50,57,62,66], .056),
    (28, [47,55,59,64], .062), (24, [48,52,55,62], .076),
    (33, [45,52,55,60], .067), (35, [47,54,59,62], .068),
    (24, [48,55,59,64], .081), (26, [50,57,62,69], .087),
    (31, [50,55,59,66], .108), (26, [50,54,57,62], .092),
    (28, [52,55,59,66], .093), (24, [48,55,59,64], .113),
    (26, [50,57,62,66], .091), (28, [52,55,59,66], .057),
]
for bar, (root, chord, level) in enumerate(bars):
    at = bar * 4 * beat
    bowed(at, root, 2.52, level*1.86, 0)
    for i, n in enumerate(chord):
        bowed(at+i*.028, n, 2.49, level, -.54+.34*i)
    if 2 <= bar <= 14:
        for j, key in enumerate([0,1,2,1,3,2,1,2]):
            when = at+j*.5*beat
            note = chord[key] + (12 if j%3 else 0)
            bell(when, note, level*(.85 if j%2 else 1.19), .66*np.sin(j*1.78), .43)
    if bar in [2,5,6,8,9,10,11,12,13,14,15]:
        drum(at, root, .54 if bar in [5,10,13] else .33)
    if 5 <= bar <= 13:
        drum(at+2.5*beat, root+12, .17)
        drum(at+3*beat, root+7, .24)

# Contact pads, atomic excitation and the scanning slit.
for j, note in enumerate([76, 71, 66, 67, 71, 83, 78]):
    bell([.16,.78,1.39,2.65,3.27,3.89,4.21][j], note, .119, .47*np.cos(2*j))
for j in range(28):
    bell(5.1+.238*j, [76,83,86,91][j%4], .033, .88*np.sin(j*.73), .58)
for j in range(32):
    t = time(.12)
    p = tau*t*tone(61+7*(j%3))
    y = (.36*noise(t,1600,7600)+np.sin(p)+.38*np.sin(2.61*p))*np.exp(-51*t)
    layer(12.5+j*beat*.5, .058*y*(1-np.exp(-900*t)), .64*np.cos(j*.5))

for at, length, db in [(3.02,3.5,.057), (9.83,3.65,.055), (13.7,3.38,.029),
                       (16.9,3,.035), (20.65,4.4,.060), (23,4.6,.068),
                       (26.96,2.27,.044), (29.27,2.4,.064), (32.1,2.87,.051),
                       (34.05,3.38,.059)]:
    air(at, length, db)
for at in [4.88, 11.97, 20.1, 24.96, 27.02, 32.42, 35.83]:
    for k,n in enumerate([64,71,76,78,83,86]):
        bell(at+k*.039, n, .052, .67*np.sin(k*2.43), 1.1)

for at, n, beats, dyn in [
    (12.42,67,2,.081), (13.75,64,1,.067), (14.38,62,1,.079),
    (15,69,2.5,.089), (16.85,67,.88,.083), (17.48,66,3.26,.077),
    (20,64,1.8,.089), (21.23,67,1.8,.087), (22.51,69,1.1,.092),
    (23.33,74,1.86,.096), (25,83,3.06,.136), (26.88,81,.87,.124),
    (27.5,78,2,.119), (28.76,76,.9,.11), (29.37,74,.89,.105),
    (30,76,2.26,.142), (31.56,79,1.31,.133), (32.5,83,2.7,.141),
    (34.37,81,.85,.122), (35,78,1.71,.113), (36.21,74,1.68,.096),
    (37.55,76,2.2,.077)]:
    flute(at, n, beats*beat, dyn, 1.55 if at in [25,30,32.5] else .45)
for j, n in enumerate([64,71,76,83,88]):
    bell(37.31+.22*j, n, .087, -.32+.17*j, 1.27)

for channel in range(2):
    t = time(3.93)
    ir = noise(t, 152, 6030)*np.exp(-2.38*t)*np.minimum(1, t*33)
    ir /= np.linalg.norm(ir)
    for dt in [.05, .088, .163, .235, .313, .468]:
        ir[round((dt+rng.uniform(0,.007))*fs)] += .16
    mix[:, channel] += fftconvolve(mix[:, channel], ir, 'full')[:len(mix)]*.49

out = sosfilt(butter(2, 28, fs=fs, btype='highpass', output='sos'), mix, axis=0)
out *= np.minimum(1,np.arange(len(out))[:,None]/(fs*.14))
out *= np.minimum(1,np.arange(len(out))[::-1,None]/(fs*1.9))**1.7
wavfile.write(sys.argv[1], fs, (.765*np.tanh(1.38*out)*32767).astype(np.int16))
