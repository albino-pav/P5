import wave
import numpy as np
import matplotlib.pyplot as plt

def load_wav(path):
    with wave.open(path, 'rb') as wf:
        fs = wf.getframerate()
        data = np.frombuffer(wf.readframes(wf.getnframes()), dtype=np.int16)
        return fs, data / 32768.0

fig, axes = plt.subplots(2, 2, figsize=(13, 8))
fig.suptitle('Envolventes ADSR con InstrumentDumb', fontsize=14, fontweight='bold')

# 1. Genérico
fs, y = load_wav('work/adsr/generico.wav')
t = np.arange(len(y)) / fs
ax = axes[0, 0]
ax.plot(t, y, lw=0.6, color='#1f77b4')
ax.axvspan(0, 0.2, color='#ffcccc', alpha=0.4, label='A (0.2 s)')
ax.axvspan(0.2, 0.5, color='#ffe5cc', alpha=0.4, label='D (0.3 s)')
ax.axvspan(0.5, 1.0, color='#ccffcc', alpha=0.4, label='S (0.5)')
ax.axvspan(1.0, 1.4, color='#ccccff', alpha=0.4, label='R (0.4 s)')
ax.axvline(1.0, color='red', ls='--', lw=1, label='NoteOff (1.0 s)')
ax.set_title('1. Envolvente ADSR genérica (A=0.2, D=0.3, S=0.5, R=0.4)')
ax.set_xlabel('Tiempo (s)'); ax.set_ylabel('Amplitud'); ax.grid(True, alpha=0.3); ax.legend(fontsize=8)

# 2. Percusivo (extinción completa)
fs, y = load_wav('work/adsr/perc_extincion.wav')
t = np.arange(len(y)) / fs
ax = axes[0, 1]
ax.plot(t, y, lw=0.6, color='#2ca02c')
ax.axvspan(0, 0.01, color='#ffcccc', alpha=0.5, label='A (0.01 s)')
ax.axvspan(0.01, 1.01, color='#ffe5cc', alpha=0.4, label='D (1.0 s), S=0')
ax.axvline(1.5, color='red', ls='--', lw=1, label='NoteOff (1.5 s)')
ax.set_title('2. Percusivo: nota pulsada hasta extinción completa')
ax.set_xlabel('Tiempo (s)'); ax.set_ylabel('Amplitud'); ax.grid(True, alpha=0.3); ax.legend(fontsize=8)

# 3. Percusivo (cortado antes de extinción)
fs, y = load_wav('work/adsr/perc_cortado.wav')
t = np.arange(len(y)) / fs
ax = axes[1, 0]
ax.plot(t, y, lw=0.6, color='#d62728')
ax.axvspan(0, 0.01, color='#ffcccc', alpha=0.5, label='A (0.01 s)')
ax.axvspan(0.01, 0.4, color='#ffe5cc', alpha=0.4, label='D interrumpido')
ax.axvspan(0.4, 0.45, color='#ccccff', alpha=0.6, label='R abrupto (0.05 s)')
ax.axvline(0.4, color='red', ls='--', lw=1, label='NoteOff (0.4 s)')
ax.set_title('3. Percusivo: NoteOff antes de extinción completa')
ax.set_xlabel('Tiempo (s)'); ax.set_ylabel('Amplitud'); ax.grid(True, alpha=0.3); ax.legend(fontsize=8)

# 4. Plano
fs, y = load_wav('work/adsr/plano.wav')
t = np.arange(len(y)) / fs
ax = axes[1, 1]
ax.plot(t, y, lw=0.6, color='#9467bd')
ax.axvspan(0, 0.1, color='#ffcccc', alpha=0.4, label='A (0.1 s)')
ax.axvspan(0.1, 1.0, color='#ccffcc', alpha=0.4, label='S=1.0 (D=0)')
ax.axvspan(1.0, 1.1, color='#ccccff', alpha=0.4, label='R (0.1 s)')
ax.axvline(1.0, color='red', ls='--', lw=1, label='NoteOff (1.0 s)')
ax.set_title('4. Instrumento plano (A=0.1, D=0.0, S=1.0, R=0.1)')
ax.set_xlabel('Tiempo (s)'); ax.set_ylabel('Amplitud'); ax.grid(True, alpha=0.3); ax.legend(fontsize=8)

plt.tight_layout()
plt.savefig('img/adsr_curvas.png', dpi=150)
print("Gráfica guardada en img/adsr_curvas.png")
