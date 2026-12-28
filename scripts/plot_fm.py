import wave
import numpy as np
import matplotlib.pyplot as plt

with wave.open('work/fm/vibrato_fm.wav', 'rb') as wf:
    fs = wf.getframerate()
    y = np.frombuffer(wf.readframes(wf.getnframes()), dtype=np.int16) / 32768.0

# Tramo estacionario [0.1 s, 0.7 s]
i0, i1 = int(0.1 * fs), int(0.7 * fs)
y_seg = y[i0:i1]
y_seg = y_seg / np.max(np.abs(y_seg))

# Frecuencia instantánea por cruces por cero ascendentes
zc = np.where((y_seg[:-1] <= 0) & (y_seg[1:] > 0))[0]
zc_exact = zc - y_seg[zc] / (y_seg[zc + 1] - y_seg[zc])
t_zc = zc_exact / fs
f_inst = 1.0 / np.diff(t_zc)
t_f = (t_zc[:-1] + t_zc[1:]) / 2.0

f0 = 220.0
N1, N2, I_st = 1.0, 0.025, 2.0
fc = N1 * f0
fm = N2 * f0
Tm = 1.0 / fm
fd = fc * (2.0 ** (I_st / 12.0) - 1.0)
f_max = fc + fd
f_min = fc - fd

plt.figure(figsize=(10, 4.8))
plt.plot(t_f, f_inst, 'o-', markersize=2.5, lw=1.2, color='#1f77b4', label='Frecuencia instantánea medida f(t)')
plt.axhline(fc, color='gray', ls=':', lw=1.2, label=f'fc = N1·f0 = {fc:.1f} Hz (N1 = {N1:g})')
plt.axhline(f_max, color='#2ca02c', ls='--', lw=1, label=f'f_max = fc + fd = {f_max:.1f} Hz (+{I_st:g} semitonos)')
plt.axhline(f_min, color='#d62728', ls='--', lw=1, label=f'f_min = fc - fd = {f_min:.1f} Hz')

t1, t2 = 0.12, 0.12 + Tm
plt.annotate('', xy=(t2, f_max + 4), xytext=(t1, f_max + 4),
             arrowprops=dict(arrowstyle='<->', color='black', lw=1.5))
plt.text((t1 + t2) / 2, f_max + 6, f'Tm = 1/(N2·f0) = {Tm:.3f} s  (fm = {fm:.1f} Hz, N2 = {N2})',
         ha='center', fontsize=9, fontweight='bold')

plt.title('Vibrato mediante Síntesis FM (La3: f0 = 220 Hz, N1 = 1, N2 = 0.025, I = 2 semitonos)')
plt.xlabel('Tiempo (s)')
plt.ylabel('Frecuencia instantánea (Hz)')
plt.ylim(f_min - 12, f_max + 18)
plt.grid(True, alpha=0.3)
plt.legend(loc='lower right', fontsize=8.5)
plt.tight_layout()
plt.savefig('img/fm_vibrato.png', dpi=150)
print("Gráfica guardada en img/fm_vibrato.png")
