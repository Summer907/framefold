"""First Light. Fourteen 4-second phrases in E, 6/8. All sounds are synthesized."""
import sys
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter, sosfilt, fftconvolve

sr = 48000
pi = np.pi
rng = np.random.default_rng(4539)
loud = np.zeros((sr*56,2))
send = np.zeros_like(loud)

def clk(length):
    return np.arange(round(length*sr))/sr

def env(t, a, b):
    return (1-np.exp(-t/a))*np.clip((t[-1]-t)/b,0,1)**1.65

def emit(start, x, pan, hall):
    i = round(start*sr)
    data = x[:len(loud)-i,None]*np.sqrt([1-pan,1+pan])
    loud[i:i+len(data)] += data
    send[i:i+len(data)] += hall*data

def air(t, lo, hi):
    y = sosfilt(butter(2, [lo,hi], btype='bandpass',fs=sr,output='sos'),rng.normal(size=len(t)))
    return y/y.std()

def freq(n):
    return 440*2**((n-69)/12)

def prism(start,n,amp,pan=.1,sustain=1):
    t = clk(sustain*3.2)
    p = 2*pi*t*freq(n)
    y = np.sin(p+.29*np.sin(p*2.01)*np.exp(-12*t))
    y += .32*np.sin(.998*p)+.25*np.sin(2.007*p)*np.exp(-3*t)
    y += .11*np.sin(4.02*p)*np.exp(-12*t)+.24*np.sin(6.91*p)*np.exp(-32*t)
    emit(start,y*amp*env(t,.005,.46)*np.exp(-1.63*t/sustain),pan,.55)

def strings(start,n,amp,duration,pan,solo=False):
    t = clk(duration)
    for side in (-1,1):
        vibrato = (.20 if solo else .13)*np.sin(32.46*t+side*.75)*np.clip(t*3,0,1)
        p = 2*pi*t*freq(n+(.025 if solo else .068)*side)+vibrato
        p += (1-np.exp(-15*t))*(-3 if solo else -.92)
        y = np.sin(p)+.33*np.sin(2*p)+.22*np.sin(3*p)+.09*np.sin(4*p)
        y += .06*np.sin(5*p)+.04*np.sin(7*p)+.029*np.sin(9*p)
        y *= .69-.26*np.cos(2*pi*(t/duration))
        attack,release = (.105,.32) if solo else (.53,1.35)
        emit(start,y*amp*env(t,attack,release),pan+side*.22,.54)

def wind(start,duration,amp,pan):
    t=clk(duration)
    y=.74*air(t,120,452)+.27*air(t,1480,3990)+air(t,40,130)
    emit(start,amp*y*np.sin(pi*t/duration)**3,pan,.47)

def drum(start,amp):
    t=clk(1.05)
    y=np.sin(2*pi*t*46+27*(1-np.exp(-24*t)))+.34*np.sin(2*pi*t*93)
    y+=.31*air(t,280,1840)*np.exp(-38*t)
    emit(start,amp*y*np.exp(-5.8*t)*env(t,.004,.09),0,.21)

# Glass, first contact, descent and changing parallax through the bonding wires.
for k,pitch in enumerate([76,83,78,80]):
    prism(.32+.61*k,pitch,.089,-.46+k*.28,1.18)
wind(.22,3.82,.04,.16)
for j in range(21):
    prism(8.35+j*.197, [88,90,95,97,99,95][j%6],.016+.014*np.cos(j*1.31),.72*np.sin(j*2),.42)
for when in [3.13,6.75,10.23,12.38,15.44,17.6,20.88,22.33,25.08,29.06,34.77,38.15,42.2,46.31,50.8]:
    wind(when,1.46 if when<21 else 2.08,.037,np.cos(when)*.43)
# A quiet pulse leaves space for the reflection. The phrase returns one octave up.
changes=[
 (40,[52,59,66,71]),(37,[52,56,63,71]),(33,[52,59,61,68]),(35,[54,61,64,71]),
 (37,[52,59,63,68]),(33,[52,59,64,69]),(40,[52,59,64,68]),(35,[54,59,63,66]),
 (37,[56,59,64,68]),(33,[52,59,64,68]),(35,[54,61,64,71]),(40,[52,56,64,71]),
 (33,[52,59,61,68]),(40,[52,59,64,68])]
for i,(base,chord) in enumerate(changes):
    at=i*4
    dynamic=[.34,.62,.86,.95,.40,.46,.79,.85,1,1.18,1.07,.87,.71,.36][i]
    for j,n in enumerate(chord):
        strings(max(0,at-.38+j*.096),n,.024*dynamic,5.33,-.48+.31*j)
    strings(at,base,.076*dynamic,4.68,-.11)
    if 1<=i<13:
        drum(at,.23*dynamic)
        prism(at,base+12,.13*dynamic,-.13,1.47)
    if i in (1,2,3,6,7,8,9,10,11):
        for j in range(12):
            n=chord[[0,2,1,3,2,1,0,1,2,3,2,0][j]]+12
            prism(at+j/3,n,.038*dynamic,.5*np.sin(2.67*j),.51)
            if j%3==0:
                drum(at+j/3,.114*dynamic)
                prism(at+j/3,base+12+(7 if j%2 else 0),.075*dynamic,.09,.47)
    if i in (2,3,8,9,10):
        for j in (1.65,2.99,3.66):
            wind(at+j-.13,.25,.024,-.2)
theme=[(0,68,.87),(1,71,.53),(1.67,73,.55),(2.33,76,1.48),(4,75,.86),
       (5,71,.56),(5.67,68,.57),(6.33,66,1.54)]
for k,(dt,n,length) in enumerate(theme):
    prism(8+dt,n,.105,-.13,.89)
    strings(24+dt,n-12,.061,length+.22,.09,True)
    strings(32+dt,n,.058,length+.21,-.15,True)
    prism(32.04+dt,n+12,.066,.22,1.15)
for j,n in enumerate([68,71,78,76]):
    prism(18.24+j*1.08,n,.082,-.42+.25*j,1.56)
for at,n,d in [(39.98,75,1.02),(41,73,.67),(41.67,71,1.54),(43.4,66,.64),(44,68,2.65)]:
    strings(at,n,.056,d+.32,.18,True)
for j,n in enumerate([59,64,68,71,76,78,83,88]):
    prism(44.84+j*.49,n,.08,-.52+.145*j,1.19)
for j,n in enumerate([52,59,64,68,71,76]):
    prism(51.44+j*.193,n,.09,.32-.12*j,1.49)
# Short perspective reflections plus a long, decorrelated hall tail.
rt=clk(3.71)
for ch in range(2):
    ir=air(rt,170,5600)*(1-np.exp(-50*rt))*np.exp(-2.06*rt)
    ir/=np.linalg.norm(ir)
    loud[:,ch]+=.88*fftconvolve(send[:,ch],ir)[:len(loud)]
t=clk(56)
gain=np.interp(t,[0,.7,4,16,18,22,24,36,41,48,53,56],[0,1,1,1,.81,.77,1,1.03,1,.97,.88,0])
master=np.tanh(loud*gain[:,None]*2.1)*.86
wavfile.write(sys.argv[1],sr,(master*32767).astype('<i2'))
