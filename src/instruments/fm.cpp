#include <iostream>
#include <math.h>
#include "fm.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

/**
 * \DONE Constructor de FM: lee N1, N2 e I (en semitonos) desde los parámetros del fichero .orc
 * y calcula el índice de modulación en radianes I_rad.
 */
FM::FM(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);

  KeyValue kv(param);

  if (!kv.to_float("N1", N1))
    N1 = 1.0f;            // Valor por defecto de portadora

  if (!kv.to_float("N2", N2))
    N2 = 1.0f;            // Valor por defecto de moduladora

  if (!kv.to_float("I", I_semitones))
    I_semitones = 0.0f;   // Sin modulación por defecto

  // Conversión de I (semitonos) a índice de modulación en radianes:
  // fd = fc * (2^(I/12) - 1) => I_rad = fd / fm = (N1 / N2) * (2^(I/12) - 1)
  if (N2 > 0.0f)
    I_rad = (N1 / N2) * (powf(2.0f, I_semitones / 12.0f) - 1.0f);
  else
    I_rad = 0.0f;

  phase_c = 0.0;
  phase_m = 0.0;
  inc_phase_c = 0.0;
  inc_phase_m = 0.0;
  A = 0.0f;
}

/**
 * \DONE Gestión de comandos MIDI: en NoteOn (9) calcula f0, fc = N1*f0 y fm = N2*f0,
 * e inicializa los incrementos de fase de portadora y moduladora.
 */
void FM::command(long cmd, long note, long vel) {
  if (cmd == 9) {         // NoteOn: inicio de la nota
    bActive = true;
    adsr.start();
    A = vel / 127.0f;

    float f0 = 440.0f * powf(2.0f, (note - 69.0f) / 12.0f);
    double fc = static_cast<double>(N1) * f0;
    double fm = static_cast<double>(N2) * f0;

    inc_phase_c = 2.0 * M_PI * fc / static_cast<double>(SamplingRate);
    inc_phase_m = 2.0 * M_PI * fm / static_cast<double>(SamplingRate);
    phase_c = 0.0;
    phase_m = 0.0;
  }
  else if (cmd == 8) {    // NoteOff: inicio de la fase release
    adsr.stop();
  }
  else if (cmd == 0) {    // EndNote: finalización inmediata
    adsr.end();
  }
}

/**
 * \DONE Síntesis FM: genera x[n] = A * sin(phase_c + I_rad * sin(phase_m))
 * manteniendo la continuidad de fase entre bloques y aplicando la envolvente ADSR.
 */
const vector<float> & FM::synthesize() {
  if (not adsr.active()) {
    x.assign(x.size(), 0);
    bActive = false;
    return x;
  }
  else if (not bActive) {
    return x;
  }

  const double two_pi = 2.0 * M_PI;
  for (unsigned int i = 0; i < x.size(); ++i) {
    x[i] = A * static_cast<float>(sin(phase_c + I_rad * sin(phase_m)));

    phase_c += inc_phase_c;
    phase_m += inc_phase_m;

    if (phase_c >= two_pi) phase_c -= two_pi;
    if (phase_m >= two_pi) phase_m -= two_pi;
  }

  adsr(x); // Aplicamos la envolvente ADSR
  return x;
}
