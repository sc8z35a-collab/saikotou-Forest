#!/usr/bin/env python3
"""Precompute periodic wave slopes and a correlated turbulent foam field."""
import numpy as np
from pathlib import Path
import zlib
from scipy.ndimage import map_coordinates
from scipy.spatial import cKDTree
out=Path(__file__).resolve().parents[1]/'assets/world'
rng=np.random.default_rng(3938801)
N=512
freq=np.fft.fftfreq(N)*N
kx,kz=np.meshgrid(freq,freq)
k=np.hypot(kx,kz)
def normal(a):return (a-np.mean(a))/np.std(a)
def field(f):
    return normal(np.fft.ifft2(np.fft.fft2(rng.normal(size=(N,N)))*f).real)
def band(w,spread):return np.exp(-.5*((k-w)/spread)**2)
def turbulent(start):
    return normal(sum(field(band(start*2**i,start*2**i*.43))*(.65**i) for i in range(6)))
def pack(name,x):
    raw=np.clip(x*255.,0.,255.).astype('u1').tobytes()
    (out/(name+'.bin')).write_bytes(zlib.compress(raw,9))
waves=field(band(18,7)*(.29+np.abs(kz)/(k+1)))+field(band(41,17))*.48+field(band(85,34))*.19
dx,dz=(normal(v) for v in np.gradient(waves))
pack('noise',np.stack([turbulent(7)*.155+.5,turbulent(28)*.175+.5,turbulent(3)*.189+.5,turbulent(10)*.19+.5],axis=-1))
xx,zz=np.meshgrid(np.arange(N),np.arange(N))
coords=np.stack([(xx+turbulent(3)*8)%N,(zz+turbulent(3)*8)%N],axis=-1)
def cells(n):
    pts=rng.random((n,2))*N
    dist=cKDTree(pts,boxsize=N).query(coords,k=2)[0]
    return np.exp(-.75*(dist[:,:,1]-dist[:,:,0]))
foam=normal(cells(1200)*.58+cells(6600)*.39+.22*turbulent(27))*.173+.46
pack('surf',np.stack([dx*.177+.5,dz*.177+.5,foam,waves*.159+.5],axis=-1))
