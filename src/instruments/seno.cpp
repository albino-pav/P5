#include <iostream>
#include <math.h>
#include "seno.h"
#include "keyvalue.h"

#include <stdlib.h>

using namespace upc;
using namespace std;

Seno::Seno(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);

  KeyValue kv(param);
  int N;
  if (!kv.to_int("N", N))
    N = 40; //default value

  // Tabla con un periodo de sinusoide
  tbl.resize(N);
  float phase = 0, step_tbl = 2 * M_PI / (float) N;
  for (int i = 0; i < N; ++i) {
    tbl[i] = sin(phase);
    phase += step_tbl;
  }
  index = 0;
  step = 0;
  A = 0;
}

void Seno::command(long cmd, long note, long vel) {
  if (cmd == 9) {        //'Key' pressed: attack begins
    bActive = true;
    adsr.start();
    index = 0;
    A = vel / 127.;
    // Note = 69 + 12 log2(f0/440)  ->  f0 = 440 * 2^((Note-69)/12)
    float f0 = 440.0 * pow(2.0, (note - 69.0) / 12.0);
    // Recorremos la tabla (N muestras = 1 periodo) a razón de N*f0/fs muestras por muestra
    step = tbl.size() * f0 / SamplingRate;
  }
  else if (cmd == 8) {   //'Key' released: sustain ends, release begins
    adsr.stop();
  }
  else if (cmd == 0) {   //Sound extinguished without waiting for release to end
    adsr.end();
  }
}

const vector<float> & Seno::synthesize() {
  if (not adsr.active()) {
    x.assign(x.size(), 0);
    bActive = false;
    return x;
  }
  else if (not bActive)
    return x;

  const unsigned int N = tbl.size();
  for (unsigned int i = 0; i < x.size(); ++i) {
    // Interpolación lineal entre la muestra anterior y la posterior
    unsigned int i0 = (unsigned int) index;     // floor(index)
    unsigned int i1 = (i0 + 1) % N;             // el siguiente del último es el primero
    float frac = index - i0;
    x[i] = A * ((1 - frac) * tbl[i0] + frac * tbl[i1]);

    index += step;
    while (index >= N) index -= N;              // continuidad de fase
  }
  adsr(x); //apply envelope to x and update internal status of ADSR

  return x;
}
