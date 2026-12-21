#!/usr/bin/env python3
"""Genera los sonidos propios que usan FicTabla (un periodo) y Sampler (notas completas).
Se crean en work/music/samples/. Uso: cd work && python3 scripts/genera_muestras.py"""
import os
import numpy as np
from scipy.io import wavfile
from scipy.signal import butter, lfilter

fs = 44100
out = os.path.join(os.path.dirname(__file__), '..', 'music', 'samples')
os.makedirs(out, exist_ok=True)
rng = np.random.default_rng(0)


def guarda(nombre, x, pico=0.9):
    x = np.asarray(x, dtype=float)
    x = pico * x / np.max(np.abs(x))
    wavfile.write(os.path.join(out, nombre), fs, (x * 32767).astype(np.int16))


def ciclo(amplitudes, N=512):
    """Un periodo de N muestras por síntesis aditiva: amplitudes[k] del armónico k+1."""
    n = np.arange(N)
    return sum(a * np.sin(2 * np.pi * (k + 1) * n / N) for k, a in enumerate(amplitudes))


# Tablas de un periodo (FicTabla)
guarda('ciclo_trompeta.wav', ciclo([1, .9, .8, .65, .5, .4, .3, .2, .12, .08]))
guarda('ciclo_organo.wav', ciclo([1, .5, 0, .3, 0, 0, 0, .25]))
guarda('ciclo_bajo.wav', ciclo([1, .6, .25, .1, .05]))
guarda('ciclo_sierra.wav', ciclo([1 / k for k in range(1, 30)]))
guarda('ciclo_piano.wav', ciclo([1, .45, .3, .12, .1, .05, .03]))


def env_exp(dur, tau):
    t = np.arange(int(dur * fs)) / fs
    return t, np.exp(-t / tau)


def ruido_filtrado(n, f1, f2):
    b, a = butter(2, [f1 / (fs / 2), f2 / (fs / 2)], btype='band')
    return lfilter(b, a, rng.standard_normal(n))


# Notas completas (Sampler)
t, e = env_exp(0.5, 0.12)
f = 50 + 100 * np.exp(-t / 0.03)                       # barrido de frecuencia descendente
guarda('bombo.wav', np.sin(2 * np.pi * np.cumsum(f) / fs) * e)

t, e = env_exp(0.3, 0.07)
guarda('caja.wav', 0.5 * np.sin(2 * np.pi * 190 * t) * np.exp(-t / 0.05)
       + ruido_filtrado(len(t), 1500, 9000) * e)

t, e = env_exp(0.12, 0.025)
guarda('charles.wav', ruido_filtrado(len(t), 7000, 16000) * e, pico=0.6)

t, e = env_exp(0.5, 0.15)
f = 110 + 60 * np.exp(-t / 0.05)
guarda('tom.wav', np.sin(2 * np.pi * np.cumsum(f) / fs) * e)

t, e = env_exp(0.15, 0.04)
guarda('maraca.wav', ruido_filtrado(len(t), 4000, 12000) * e * (1 - np.exp(-t / 0.005)), pico=0.5)

t, e = env_exp(1.5, 0.5)
guarda('plato.wav', ruido_filtrado(len(t), 3000, 18000) * e, pico=0.5)
