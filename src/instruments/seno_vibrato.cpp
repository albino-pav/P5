#include <math.h>
#include "seno_vibrato.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

// Seno por tabla con vibrato incorporado: fm (Hz) e I (semitonos) se dan en el .orc
SenoVibrato::SenoVibrato(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);

  KeyValue kv(param);
  int N;
  if (!kv.to_int("N", N)) N = 40;
  if (!kv.to_float("fm", fm)) fm = 5;
  if (!kv.to_float("I", I)) I = 0.5;

  tbl.resize(N);
  for (int i = 0; i < N; ++i) tbl[i] = sin(2 * M_PI * i / N);
  index = step0 = fase_m = 0;
  inc_m = 2 * M_PI * fm / SamplingRate;
  A = 0;
}

void SenoVibrato::command(long cmd, long note, long vel) {
  if (cmd == 9) {
    bActive = true;
    adsr.start();
    index = fase_m = 0;
    A = vel / 127.;
    double f0 = 440.0 * pow(2.0, (note - 69.0) / 12.0);
    step0 = tbl.size() * f0 / SamplingRate;
  }
  else if (cmd == 8) adsr.stop();
  else if (cmd == 0) adsr.end();
}

const vector<float> & SenoVibrato::synthesize() {
  if (not adsr.active()) {
    x.assign(x.size(), 0);
    bActive = false;
    return x;
  }
  else if (not bActive)
    return x;

  const unsigned int N = tbl.size();
  for (unsigned int i = 0; i < x.size(); ++i) {
    unsigned int i0 = (unsigned int) index, i1 = (i0 + 1) % N;
    float frac = index - i0;
    x[i] = A * ((1 - frac) * tbl[i0] + frac * tbl[i1]);
    // el pitch oscila +-I semitonos alrededor de la nota
    index += step0 * pow(2.0, I / 12.0 * sin(fase_m));
    while (index >= N) index -= N;
    fase_m += inc_m;
    if (fase_m > 2 * M_PI) fase_m -= 2 * M_PI;
  }
  adsr(x);
  return x;
}
