import wave
import numpy as np
import matplotlib.pyplot as plt

with wave.open('work/seno/nota_la4.wav', 'rb') as wf:
    fs = wf.getframerate()
    y = np.frombuffer(wf.readframes(wf.getnframes()), dtype=np.int16) / 32768.0

f0 = 440.0
N = 16
T = 1.0 / f0
n_samples = int(np.ceil(fs * T)) + 1

# Buscamos un cruce por cero ascendente en la zona estable (sustain, t > 0.25 s)
start = int(0.25 * fs)
while not (y[start] <= 0 and y[start + 1] > 0):
    start += 1

y_period = y[start : start + n_samples]
y_period = y_period / np.max(np.abs(y_period))
# Ajustamos el origen temporal al cruce exacto por cero
frac_offset = -y_period[0] / (y_period[1] - y_period[0])
t_sig = (np.arange(n_samples) - frac_offset) / fs * 1000.0

# Valores exactos almacenados en la tabla de tamaño N=16
t_tbl = np.arange(N + 1) / N * T * 1000.0
y_tbl = np.sin(2 * np.pi * np.arange(N + 1) / N)

plt.figure(figsize=(10, 5))
plt.plot(t_tbl, y_tbl, 'o', markersize=9, color='#d62728', label='Valores de la tabla (N=16)', zorder=3)
plt.plot(t_sig, y_period, 'o', markersize=4, color='#1f77b4', label='Señal generada por interpolación lineal (La4 = 440 Hz)', zorder=2)

plt.title('Síntesis por tabla con interpolación lineal: Tabla (N=16) vs. Señal generada')
plt.xlabel('Tiempo (ms)')
plt.ylabel('Amplitud')
plt.grid(True, alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig('img/seno_tabla.png', dpi=150)
print("Gráfica guardada en img/seno_tabla.png")
