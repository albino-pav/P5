#include <iostream>
#include <math.h>
#include "seno.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

/**
 * \DONE Constructor de Seno: lee el tamaño de la tabla N de los parámetros
 * y almacena un periodo completo de una sinusoide.
 */
Seno::Seno(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);

  KeyValue kv(param);
  int N;

  if (!kv.to_int("N", N))
    N = 40; // Valor por defecto al no especificar N

  // Inicializamos la tabla con un periodo completo de sinusoide [0, 2*pi)
  tbl.resize(N);
  float phase = 0.0f;
  float phase_step = 2.0f * M_PI / static_cast<float>(N);
  index = 0.0f;
  step = 0.0f;
  for (int i = 0; i < N; ++i) {
    tbl[i] = sin(phase);
    phase += phase_step;
  }
}

/**
 * \DONE Gestión de comandos MIDI: en NoteOn (9) calcula la frecuencia fundamental f0
 * a partir de la nota MIDI y determina el paso (step) para recorrer la tabla.
 */
void Seno::command(long cmd, long note, long vel) {
  if (cmd == 9) {        // NoteOn: comienza el ataque
    bActive = true;
    adsr.start();
    index = 0.0f;
    A = vel / 127.0f;

    // Conversión de nota MIDI a frecuencia fundamental: f0 = 440 * 2^((note - 69) / 12)
    float f0 = 440.0f * powf(2.0f, (note - 69.0f) / 12.0f);
    // Incremento de índice por muestra para recorrer tbl.size() muestras en un periodo (SamplingRate / f0)
    step = tbl.size() * f0 / static_cast<float>(SamplingRate);
  }
  else if (cmd == 8) {   // NoteOff: finaliza sustain y comienza release
    adsr.stop();
  }
  else if (cmd == 0) {   // EndNote: apagado inmediato sin esperar al release
    adsr.end();
  }
}

/**
 * \DONE Síntesis por tabla con interpolación lineal circular y continuidad de fase.
 */
const vector<float> & Seno::synthesize() {
  if (not adsr.active()) {
    x.assign(x.size(), 0);
    bActive = false;
    return x;
  }
  else if (not bActive) {
    return x;
  }

  unsigned int N = tbl.size();
  for (unsigned int i = 0; i < x.size(); ++i) {
    // Índices enteros anterior (i0) y posterior (i1, circular) al índice real
    unsigned int i0 = static_cast<unsigned int>(index);
    unsigned int i1 = (i0 + 1) % N;
    float frac = index - static_cast<float>(i0);

    // Interpolación lineal entre tbl[i0] y tbl[i1]
    x[i] = A * (tbl[i0] + frac * (tbl[i1] - tbl[i0]));

    // Avanzamos el índice manteniendo continuidad de fase y ajuste circular
    index += step;
    while (index >= N)
      index -= N;
  }

  adsr(x); // Aplicamos la envolvente ADSR al bloque sintetizado
  return x;
}
