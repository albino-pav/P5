#!/usr/bin/env python3
"""Genera todas las gráficas de la memoria en ../img. Uso: cd work && python3 scripts/graficas.py
(antes hay que haber ejecutado scripts/genera_audios.sh)"""
import os
import numpy as np
import matplotlib
matplotlib.use('Agg')
import matplotlib.pyplot as plt
from scipy.io import wavfile
from scipy.signal import hilbert, spectrogram

W = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..')
IMG = os.path.join(W, '..', 'img')
os.makedirs(IMG, exist_ok=True)
ROJO, AZUL, VERDE, GRIS = '#c0392b', '#1f4e8c', '#1e8449', '#b8c4d6'
plt.rcParams.update({'font.size': 10, 'axes.grid': True, 'grid.alpha': .3})


def lee(f):
    fs, x = wavfile.read(os.path.join(W, f))
    return fs, x / 32768.0


def guarda(fig, nombre):
    fig.tight_layout()
    fig.savefig(os.path.join(IMG, nombre), dpi=120)
    plt.close(fig)


def flecha_h(ax, x0, x1, y, txt, c=ROJO):
    ax.annotate('', (x0, y), (x1, y), arrowprops=dict(arrowstyle='<->', color=c))
    if x1 - x0 < .2:   # flecha corta: texto a la derecha para que no se monte
        ax.text(x1 + .01, y, txt, color=c, ha='left', va='center')
    else:
        ax.text((x0 + x1) / 2, y + .03, txt, color=c, ha='center', va='bottom')


def flecha_v(ax, x, y0, y1, txt, c=VERDE):
    ax.annotate('', (x, y1), (x, y0), arrowprops=dict(arrowstyle='->', color=c, lw=2.5, mutation_scale=20))
    ax.text(x + .02, (y0 + y1) / 2, txt, color=c, ha='left', va='center')


def envolvente(x, fs):
    e = np.abs(hilbert(x))
    k = int(.004 * fs)
    e = np.convolve(e, np.ones(k) / k, 'same')
    return e


def plot_adsr(ax, f, toff, titulo):
    fs, x = lee(f)
    m = np.abs(x).max()
    x = x / m
    t = np.arange(len(x)) / fs
    ax.fill_between(t, x, -x, color=GRIS, lw=0) if False else ax.plot(t, x, color=GRIS, lw=.4, label='senyal')
    ax.plot(t, envolvente(x, fs) / envolvente(x, fs).max(), color=AZUL, lw=2, label='envolvent')
    ax.axvline(0, color='k', lw=1); ax.axvline(toff, color='k', lw=1)
    ax.text(.01, -1.05, 'NoteOn', fontsize=8); ax.text(toff + .01, -1.05, 'NoteOff', fontsize=8)
    ax.set(title=titulo, xlabel='t [s]', ylabel='amplitud normalitzada', ylim=(-1.15, 1.3), xlim=(-.02, t[-1]))
    return t


# --- ADSR ---------------------------------------------------------------
fig, ax = plt.subplots(figsize=(9, 4))
plot_adsr(ax, 'adsr/generica.wav', 1.5, 'ADSR genèrica (A=0.15 s, D=0.25 s, S=0.5, R=0.4 s)')
flecha_h(ax, 0, .15, 1.12, ''); ax.text(.075, 1.15, 'A=0.15 s', color=ROJO, ha='center', va='bottom', fontsize=8)
flecha_h(ax, .15, .4, 1.12, 'D = 0.25 s')
flecha_h(ax, 1.5, 1.9, 1.12, 'R = 0.4 s')
for v in (.15, .4, 1.9): ax.axvline(v, color=ROJO, ls=':', lw=.8)
flecha_v(ax, 1.0, 0, .5, 'manteniment\nS = 0.5 (amplitud)')
ax.legend(loc='lower right', fontsize=8)
guarda(fig, 'adsr_generica.png')

fig, axs = plt.subplots(2, 1, figsize=(9, 6))
plot_adsr(axs[0], 'adsr/percusiva_mantenida.wav', 2.5,
          'Percussiva, nota mantinguda fins que s\'apaga sola (A=5 ms, D=1.5 s, S=0, R=0.05 s)')
flecha_h(axs[0], 0, 1.5, 1.08, 'caiguda D = 1.5 s fins a S = 0: la nota s\'apaga sola')
axs[0].text(2.45, .2, 'NoteOff\n(ja apagada,\nno fa res)', fontsize=8, ha='right')
plot_adsr(axs[1], 'adsr/percusiva_soltada.wav', .5, 'Percussiva, nota deixada anar abans d\'apagar-se (NoteOff a 0.5 s)')
flecha_h(axs[1], 0, .5, 1.08, 'caiguda (interrompuda)')
axs[1].annotate('alliberament brusc\nR = 0.05 s', (.52, .3), (.9, .75), color=ROJO, arrowprops=dict(arrowstyle='->', color=ROJO))
guarda(fig, 'adsr_percusiva.png')

fig, ax = plt.subplots(figsize=(9, 4))
plot_adsr(ax, 'adsr/plana.wav', 1.5, 'Plana, tipus corda fregada (A=60 ms, D=10 ms, S=1, R=80 ms)')
flecha_h(ax, 0, .06, 1.12, 'A = 60 ms'); flecha_h(ax, 1.5, 1.58, 1.12, 'R = 80 ms')
flecha_v(ax, .75, 0, 1, 'manteniment\nS = 1 (amplitud,\nsense sobrecàrrega)')
ax.legend(loc='lower right', fontsize=8)
guarda(fig, 'adsr_plana.png')

# --- Seno: tabla y señal generada (un solo periodo, desde el máximo) ---
N, fs, f0 = 16, 44100, 880.0
tbl = np.sin(2 * np.pi * np.arange(N) / N)
step = N * f0 / fs
idx0 = N / 4                                   # empezamos en el máximo de la tabla
M = int(np.ceil(N / step)) + 1                 # muestras de un periodo
idx = (idx0 + step * np.arange(M)) % N
i0 = np.floor(idx).astype(int); fr = idx - i0
y = (1 - fr) * tbl[i0] + fr * tbl[(i0 + 1) % N]
fig, axs = plt.subplots(2, 1, figsize=(9, 6.5))
axs[0].stem(np.arange(N), tbl, basefmt=' ')
axs[0].set(title=f'Taula: un període de sinus amb N = {N} mostres', xlabel='índex de la taula k', ylabel='tbl[k]')
n = np.arange(M)
tt = np.linspace(0, N / step, 400)
axs[1].plot(tt, np.cos(2 * np.pi * tt * step / N), color=GRIS, lw=1, label='sinus ideal de 880 Hz')
kk = np.arange(N + 1)
axs[1].plot(kk / step, tbl[(kk + N // 4) % N], 'o', mfc='none', mec='#e67e22', ms=9, mew=1.5, label='valors de la taula')
axs[1].plot(n, y, 'o', color=AZUL, ms=4, label='mostres generades (interpolació lineal)')
axs[1].set(title=f'Nota La5 (880 Hz): un sol període començant al màxim, pas = N·f0/fs = {step:.3f}',
           xlabel='n (mostres a 44.1 kHz)', ylabel='x[n]', xlim=(-1, M))
axs[1].legend(loc='lower left', fontsize=8)
guarda(fig, 'seno_tabla.png')


def espectrograma(ax, x, fs, nper, fmin, fmax, titulo, t_lim=None):
    f, t, S = spectrogram(x, fs, window='hann', nperseg=nper, noverlap=nper - 64, nfft=4 * nper)
    S = 10 * np.log10(S + 1e-12)
    sel = (f >= fmin) & (f <= fmax)
    ax.pcolormesh(t, f[sel], S[sel], shading='auto', cmap='magma', vmin=S[sel].max() - 60, vmax=S[sel].max())
    ax.set(title=titulo, xlabel='t [s]', ylabel='f [Hz]', ylim=(fmin, fmax))
    if t_lim: ax.set_xlim(t_lim)
    ax.grid(False)


fig, axs = plt.subplots(1, 2, figsize=(11, 4))
fs, x = lee('seno/doremi_dumb.wav'); espectrograma(axs[0], x, fs, 2048, 0, 1500, 'InstrumentDumb: sempre 1102.5 Hz')
fs, x = lee('seno/doremi_seno.wav'); espectrograma(axs[1], x, fs, 2048, 0, 1500, 'Seno: escala Do4-Do5 correcta')
guarda(fig, 'dumb_vs_seno.png')

# --- Trémolo ---
fs, x = lee('efectos/tremolo.wav'); x = x / np.abs(x).max()
t = np.arange(len(x)) / fs
A, fm = .25, 4
fig, ax = plt.subplots(figsize=(9, 4))
ax.plot(t, x, color=GRIS, lw=.4, label='senyal (sinus 440 Hz)')
ax.plot(t, ((2 - A) + A * np.sin(2 * np.pi * fm * t)) / (2 - A + A) , color=AZUL, lw=2,
        label='moduladora [(2-A) + A·sin(2π fm t)] / 2 (codi de tremolo.cpp)')
ax.axhline(1, color=ROJO, ls='--', lw=.8); ax.axhline(1 - A, color=ROJO, ls='--', lw=.8)
ax.text(1.0, 1.0, 'màx = 1', color=ROJO, ha='right', va='bottom'); ax.text(1.0, 1 - A, 'mín = 1-A = 0.75', color=ROJO, ha='right', va='top')
flecha_h(ax, 1 / 16, 1 / 16 + 1 / fm, 1.1, f'període 1/fm = 0.25 s  (fm = {fm} Hz)')
flecha_v(ax, .56, 1 - A, 1, 'excursió = A = 0.25')
ax.set(title='Trémolo: A = 0.25, fm = 4 Hz', xlabel='t [s]', ylabel='amplitud normalitzada', ylim=(-1.1, 1.3), xlim=(0, 1))
ax.legend(loc='lower right', fontsize=8)
guarda(fig, 'tremolo.png')


def vibrato_plot(f, titulo, finst, f0, periodo, nombre, t_puja, t_baixa):
    """finst: frecuencia instantánea teórica f(t); se dibuja encima del espectrograma."""
    fs, x = lee(f)
    fig, ax = plt.subplots(figsize=(9, 4.5))
    espectrograma(ax, x, fs, 4096, f0 - 90, f0 + 90, titulo, (0.05, 1.95))
    tt = np.linspace(0, 2, 2000); ff = finst(tt)
    fmax_, fmin_ = ff.max(), ff.min()
    for v, txt in ((fmax_, f'màx = {fmax_:.1f} Hz'), (f0, f'f0 = {f0:.0f} Hz'), (fmin_, f'mín = {fmin_:.1f} Hz')):
        ax.axhline(v, color='w', ls='--', lw=.8)
        ax.text(1.94, v + 2, txt, color='w', ha='right', va='bottom', fontsize=9)
    t1 = t_puja - periodo / 4
    ax.annotate('', (t1, f0 + 72), (t1 + periodo, f0 + 72), arrowprops=dict(arrowstyle='<->', color='w'))
    ax.text(t1 + periodo / 2, f0 + 75, f'període 1/fm = {periodo} s', color='w', ha='center')
    ax.annotate('la freqüència puja', (t_puja, finst(t_puja)), (t_puja - .15, f0 - 75), color='cyan',
                arrowprops=dict(arrowstyle='->', color='cyan'), ha='center')
    ax.annotate('la freqüència baixa', (t_baixa, finst(t_baixa)), (t_baixa + .15, f0 - 75), color='cyan',
                arrowprops=dict(arrowstyle='->', color='cyan'), ha='center')
    guarda(fig, nombre)


def vibrato_temps(f, titulo, finst, t0, periodo, t_alta, t_baixa, nombre, t_puja, t_baixa_txt):
    """Gráfica tiempo-amplitud: un periodo de vibrato y dos ampliaciones (frecuencia alta y baja)."""
    fs, x = lee(f); x = x / np.abs(x).max()
    t = np.arange(len(x)) / fs
    fig = plt.figure(figsize=(10, 7))
    gs = fig.add_gridspec(2, 2, height_ratios=[1.2, 1])
    ax = fig.add_subplot(gs[0, :])
    sel = (t >= t0) & (t <= t0 + periodo)
    ax.plot(t[sel], x[sel], color=AZUL, lw=.8)
    ax.set(title=titulo, xlabel='t [s]', ylabel='amplitud', ylim=(-1.75, 1.9), xlim=(t0, t0 + periodo))
    ax2 = ax.twinx()
    ax2.plot(t[sel], finst(t[sel]), color=ROJO, lw=2)
    ax2.set_ylabel('freqüència instantània [Hz]', color=ROJO); ax2.tick_params(axis='y', colors=ROJO)
    fa, fb = finst(t_alta), finst(t_baixa)
    lo, hi = fb - (fa - fb) * 1.2, fa + (fa - fb) * .6
    ax2.set_ylim(lo, hi); ax2.grid(False)
    for tc, txt, c in ((t_alta, f'oscil·lacions juntes\nf màx = {fa:.1f} Hz', VERDE),
                       (t_baixa, f'oscil·lacions separades\nf mín = {fb:.1f} Hz', '#8e44ad')):
        ax.axvspan(tc - .0125, tc + .0125, color=c, alpha=.15)
        ax.text(tc, 1.25, txt, color=c, ha='center', va='bottom', fontsize=9)
    for tc, txt in ((t_puja, 'la freqüència puja:\noscil·lacions cada cop més juntes'),
                    (t_baixa_txt, 'la freqüència baixa:\noscil·lacions cada cop més separades')):
        ax.text(tc, -1.2, txt, ha='center', va='top', color=ROJO, fontsize=8.5)
    for k, (tc, c, nom) in enumerate(((t_alta, VERDE, 'freqüència alta'), (t_baixa, '#8e44ad', 'freqüència baixa'))):
        axz = fig.add_subplot(gs[1, k])
        s2 = (t >= tc - .0125) & (t <= tc + .0125)
        axz.plot((t[s2] - tc) * 1000, x[s2], color=c, lw=1.5)
        fc_ = finst(tc); T = 1000 / fc_
        axz.annotate('', (-T / 2, 1.15), (T / 2, 1.15), arrowprops=dict(arrowstyle='<->', color=c))
        axz.text(0, 1.2, f'T = 1/f = {T:.1f} ms', color=c, ha='center', va='bottom')
        axz.set(title=f'Ampliació a t = {tc} s ({nom}, {fc_:.1f} Hz)', xlabel='t - t0 [ms]', ylim=(-1.2, 1.6), xlim=(-12.5, 12.5))
    guarda(fig, nombre)


# Vibrato (efecto): la salida lee la entrada a ritmo 1 - I_lin sin(2 pi fm t)
# Para que se vea en el tiempo: nota grave (La2, 110 Hz), vibrato exagerado (I = 4 semitonos) y lento (fm = 2 Hz)
I_lin = 1 - 2 ** (-4 / 12)
vibrato_temps('efectos/vibrato_grafica.wav',
              f'Vibrato (efecte amb búfer): La2 = 110 Hz, I = 4 semitons, fm = 2 Hz → període del vibrato 1/fm = 0.5 s',
              lambda t: 110 * (1 - I_lin * np.sin(2 * np.pi * 2 * t)), .5, .5, .875, .625, 'vibrato.png', .75, .94)

# Vibrato con InstrumentFM: f(t) = fc + I fm cos(2 pi fm t)
fm = 0.0181818 * 110; r = 2 ** (8 / 12); I = (110 / fm) * (r - 1) / (r + 1)
vibrato_temps('fm/vibrato_fm_grafica.wav',
              f'Vibrato amb InstrumentFM: N1 = 1, N2 = 0.0181818 (fm = 2 Hz), ISEMI = 8 → I = {I:.2f}, f0 = 110 Hz',
              lambda t: 110 + I * fm * np.cos(2 * np.pi * fm * t), .375, .5, .5, .75, 'fm_vibrato.png', .81, .625)

# --- Distorsión ---
fs, x = lee('ejemplos/nota_distorsion.wav'); x = x / np.abs(x).max()
seg = x[int(.5 * fs):int(.5 * fs) + int(.015 * fs)]
t = np.arange(len(seg)) / fs * 1000
fig, axs = plt.subplots(1, 2, figsize=(11, 3.6))
fs, x0 = lee('ejemplos/nota_sin_distorsion.wav')
ent = x0[int(.5 * fs):int(.5 * fs) + len(seg)]; ent = ent / np.abs(x0).max()
axs[0].plot(t, ent, '--', color='gray', lw=1, label='entrada (sinus 220 Hz)')
axs[0].plot(t, seg, color=AZUL, lw=2, label='sortida tanh(G·x)/tanh(G), G = 8')
axs[0].set(title='Distorsió: forma d\'ona', xlabel='t [ms]'); axs[0].legend(fontsize=7, loc='lower right')
X = 20 * np.log10(np.abs(np.fft.rfft(x[int(.3 * fs):int(1.3 * fs)] * np.hanning(fs))) + 1e-9)
f = np.fft.rfftfreq(fs, 1 / fs)
axs[1].plot(f, X - X.max(), color=AZUL, lw=1)
for k in (1, 3, 5, 7, 9): axs[1].text(220 * k, 3, f'{k}f0', color=ROJO, ha='center', fontsize=8)
axs[1].set(title='Espectre: apareixen harmònics senars', xlabel='f [Hz]', ylabel='dB', xlim=(0, 2500), ylim=(-90, 10))
guarda(fig, 'distorsion.png')

# --- Espectros FM: clarinete y campana ---
fig, axs = plt.subplots(2, 1, figsize=(9, 6))
for ax, f, ini, tit, marcas in (
        (axs[0], 'doremi/clarinete.wav', .2, 'Clarinet: N1=3, N2=2 → fc=3f0, fm=2f0 → només harmònics senars', [1, 3, 5, 7, 9, 11]),
        (axs[1], 'doremi/campana.wav', .01, 'Campana: N1=1, N2=1.4 → parcials a f0·|1 ± 1.4k| (inharmònics)', [])):
    fs, x = lee(f)
    s = x[int(ini * fs):int(ini * fs) + 8192] * np.hanning(8192)
    X = 20 * np.log10(np.abs(np.fft.rfft(s, 4 * 8192)) + 1e-9)
    fr = np.fft.rfftfreq(4 * 8192, 1 / fs)
    ax.plot(fr, X - X.max(), color=AZUL, lw=1)
    for k in marcas: ax.text(261.6 * k, 3, f'{k}f0', color=ROJO, ha='center', fontsize=8)
    if not marcas:
        for k in range(0, 9):
            for s_ in (1, -1):
                v = abs(1 + s_ * 1.4 * k) * 261.6
                if v < 3200: ax.axvline(v, color=ROJO, ls=':', lw=.6)
    ax.set(title=tit, ylabel='dB', xlim=(0, 3200), ylim=(-80, 8))
axs[1].set_xlabel('f [Hz]  (nota Do4, f0 = 261.6 Hz)')
guarda(fig, 'fm_espectros.png')
print('Gràfiques a', os.path.abspath(IMG))
