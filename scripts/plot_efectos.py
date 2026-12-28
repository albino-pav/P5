import wave
import numpy as np
import matplotlib.pyplot as plt

def load_wav(path):
    with wave.open(path, 'rb') as wf:
        fs = wf.getframerate()
        data = np.frombuffer(wf.readframes(wf.getnframes()), dtype=np.int16) / 32768.0
        return fs, data

# --- 1. GRÁFICA DE TRÉMOLO ---
fs, y = load_wav('work/efectos/tremolo.wav')
# Recortamos tramo estacionario [0.1 s, 0.7 s] (3 periodos de fm = 5 Hz)
i0, i1 = int(0.1 * fs), int(0.7 * fs)
y_tr = y[i0:i1]
y_tr = y_tr / np.max(np.abs(y_tr))
t_tr = np.arange(len(y_tr)) / fs

fm_tr, A_tr = 5.0, 0.6
Tm_tr = 1.0 / fm_tr
# Envolvente teórica de tremolo.cpp: ((2 - A) + A * sin(fase)) / 2
env_max = 1.0
env_min = 1.0 - A_tr

plt.figure(figsize=(10, 4.5))
plt.plot(t_tr, y_tr, lw=0.6, color='#1f77b4', label='Señal sinusoidal con Trémolo (f0 = 220 Hz)')
plt.axhline(env_max, color='#2ca02c', ls='--', lw=1, label=f'Amplitud máxima = 1.0')
plt.axhline(env_min, color='#d62728', ls='--', lw=1, label=f'Amplitud mínima = 1 - A = {env_min:.1f} (A = {A_tr})')

# Flecha indicando el periodo de modulación Tm = 1/fm
t_p1, t_p2 = 0.05, 0.05 + Tm_tr
plt.annotate('', xy=(t_p2, 1.08), xytext=(t_p1, 1.08),
             arrowprops=dict(arrowstyle='<->', color='black', lw=1.5))
plt.text((t_p1 + t_p2) / 2, 1.12, f'Tm = 1/fm = {Tm_tr:.2f} s  (fm = {fm_tr:.0f} Hz)',
         ha='center', fontsize=9, fontweight='bold')

plt.title('Efecto Trémolo sobre señal sinusoidal (fm = 5 Hz, A = 0.6)')
plt.xlabel('Tiempo (s)')
plt.ylabel('Amplitud normalizada')
plt.ylim(-1.15, 1.25)
plt.grid(True, alpha=0.3)
plt.legend(loc='lower right', fontsize=8.5)
plt.tight_layout()
plt.savefig('img/efecto_tremolo.png', dpi=150)

# --- 2. GRÁFICA DE VIBRATO ---
fs, y = load_wav('work/efectos/vibrato.wav')
i0, i1 = int(0.1 * fs), int(0.7 * fs)
y_vb = y[i0:i1]
y_vb = y_vb / np.max(np.abs(y_vb))
t_vb = np.arange(len(y_vb)) / fs

# Estimación de frecuencia instantánea mediante cruces por cero ascendentes
zc = np.where((y_vb[:-1] <= 0) & (y_vb[1:] > 0))[0]
zc_exact = zc - y_vb[zc] / (y_vb[zc + 1] - y_vb[zc])
t_zc = zc_exact / fs
f_inst = 1.0 / np.diff(t_zc)
t_f = (t_zc[:-1] + t_zc[1:]) / 2.0

f0_vb, fm_vb, I_vb = 110.0, 5.0, 4.0
Tm_vb = 1.0 / fm_vb
I_lin = 1.0 - 2.0 ** (-I_vb / 12.0)
f_min = f0_vb * (1.0 - I_lin)
f_max = f0_vb * (1.0 + I_lin)

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 6.5), sharex=True)
fig.suptitle('Efecto Vibrato sobre señal sinusoidal (f0 = 110 Hz, fm = 5 Hz, I = 4 semitonos)',
             fontsize=12, fontweight='bold')

# Panel superior: forma de onda (compresión/expansión de ciclos)
ax1.plot(t_vb, y_vb, lw=0.9, color='#1f77b4')
ax1.set_title('Forma de onda: los ciclos se comprimen (f > f0) y se expanden (f < f0)')
ax1.set_ylabel('Amplitud')
ax1.grid(True, alpha=0.3)

# Panel inferior: frecuencia instantánea
ax2.plot(t_f, f_inst, 'o-', markersize=3, lw=1.2, color='#ff7f0e', label='Frecuencia instantánea medida f(t)')
ax2.axhline(f0_vb, color='gray', ls=':', lw=1, label=f'f0 = {f0_vb:.1f} Hz')
ax2.axhline(f_max, color='#2ca02c', ls='--', lw=1, label=f'f_max = f0·(2 - 2^(-I/12)) = {f_max:.1f} Hz')
ax2.axhline(f_min, color='#d62728', ls='--', lw=1, label=f'f_min = f0·2^(-I/12) = {f_min:.1f} Hz (-{I_vb:.0f} semitonos)')

# Flecha de periodo Tm = 1/fm
t_m1, t_m2 = 0.15, 0.15 + Tm_vb
ax2.annotate('', xy=(t_m2, f_max + 4), xytext=(t_m1, f_max + 4),
             arrowprops=dict(arrowstyle='<->', color='black', lw=1.5))
ax2.text((t_m1 + t_m2) / 2, f_max + 6, f'Tm = 1/fm = {Tm_vb:.2f} s  (fm = {fm_vb:.0f} Hz)',
         ha='center', fontsize=9, fontweight='bold')

ax2.set_title('Evolución de la frecuencia instantánea')
ax2.set_xlabel('Tiempo (s)')
ax2.set_ylabel('Frecuencia (Hz)')
ax2.set_ylim(f_min - 10, f_max + 15)
ax2.grid(True, alpha=0.3)
ax2.legend(loc='lower right', fontsize=8)

plt.tight_layout()
plt.savefig('img/efecto_vibrato.png', dpi=150)
print("Gráficas guardadas en img/efecto_tremolo.png y img/efecto_vibrato.png")
