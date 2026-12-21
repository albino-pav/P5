#!/usr/bin/env python3
"""Escribe music/political_science.sco: fragmento (8 compases x 2) al estilo de 'Political Science'
de Randy Newman: piano de vodevil con bajo 'oom-pah'. Transcripción aproximada, hecha a mano.
Canales: 1 melodía (piano FM + Eco), 2 bajo, 3 acordes (piano + Trémolo), 4 bombo, 5 charles, 6 plato.
120 ticks por negra."""
import os
Q = 120
ev = []   # (tick, cmd, canal, nota, vel)


def nota(t, c, n, d, v=90):
    ev.append((t, 9, c, n, v)); ev.append((t + d - 6, 8, c, n, 64))


C, A7, Dm, D7, G7, F, E7, Am = ([48, 60, 64, 67], [45, 61, 64, 67], [50, 62, 65, 69], [50, 60, 62, 66],
                                 [43, 59, 62, 65], [41, 60, 65, 69], [40, 59, 62, 68], [45, 60, 64, 69])
acordes = [C, A7, D7, G7, C, E7, Am, D7, F, C, D7, G7, C, A7, D7, G7]
# melodía: (nota, duración en corcheas); 8 corcheas por compás
mel = [[(67, 1), (69, 1), (67, 2), (64, 2), (60, 2)],
       [(61, 2), (64, 2), (69, 4)],
       [(66, 1), (67, 1), (69, 2), (72, 2), (69, 2)],
       [(67, 6), (0, 2)],
       [(67, 1), (69, 1), (67, 2), (64, 2), (72, 2)],
       [(71, 2), (68, 2), (64, 4)],
       [(69, 2), (72, 2), (76, 2), (74, 2)],
       [(72, 2), (69, 2), (66, 4)],
       [(65, 1), (67, 1), (69, 2), (72, 2), (77, 2)],
       [(76, 2), (72, 2), (67, 4)],
       [(66, 2), (69, 2), (72, 2), (74, 2)],
       [(71, 4), (67, 2), (65, 2)],
       [(64, 1), (67, 1), (72, 2), (76, 2), (79, 2)],
       [(76, 2), (73, 2), (69, 4)],
       [(74, 2), (72, 2), (69, 2), (66, 2)],
       [(67, 2), (71, 2), (74, 4)]]

ini = 4 * Q          # un compás de introducción solo con el acompañamiento
nota(0, 6, 60, Q, 60)
for b, ac in enumerate([C] + acordes + [C]):
    t0 = b * 4 * Q
    bajo, resto = ac[0], ac[1:]
    for k in range(4):
        t = t0 + k * Q
        if k % 2 == 0:
            nota(t, 2, bajo - 12 + (7 if k == 2 else 0), Q, 100)   # oom: fundamental y quinta
            nota(t, 4, 36, Q, 90)
        else:
            for n in resto:
                nota(t, 3, n, Q // 2, 55)                          # pah: acorde corto
            nota(t, 5, 42, Q // 2, 70)
for b, frase in enumerate(mel):
    t = ini + b * 4 * Q
    for n, d in frase:
        if n:
            nota(t, 1, n, d * Q // 2, 100)
        t += d * Q // 2
fin = (len(acordes) + 1) * 4 * Q
nota(fin, 6, 60, Q, 80)
for n in C[1:]:
    nota(fin, 1, n + 12, 2 * Q, 90)

ev.sort(key=lambda e: (e[0], e[1] != 12, e[1]))
lineas = ['# Fragmento al estilo de "Political Science" (Randy Newman), transcripción aproximada',
          '0\t12\t1\t1\t1', '0\t12\t3\t2\t1']
t_ant = 0
for t, cmd, c, n, v in ev:
    lineas.append(f'{t - t_ant}\t{cmd}\t{c}\t{n}\t{v}'); t_ant = t
lineas.append(f'{4 * Q}\t0\t1\t0\t0')     # deja sonar el eco del final
open(os.path.join(os.path.dirname(__file__), '..', 'music', 'political_science.sco'), 'w').write('\n'.join(lineas) + '\n')
