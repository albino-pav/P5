#include <math.h>
#include "instrument_fm.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

// x[n] = A e[n] sin(2 pi fc n/fs + I[n] sin(2 pi fm n/fs)),  fc = N1 f0, fm = N2 f0
// I[n] = I1 + (I2 - I1) e[n]  (el índice sigue la envolvente, como propone Chowning)
InstrumentFM::InstrumentFM(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);
  env.resize(BSIZE);

  KeyValue kv(param);
  if (!kv.to_float("N1", N1)) N1 = 1;
  if (!kv.to_float("N2", N2)) N2 = 1;
  float I;
  if (!kv.to_float("I", I)) I = 1;
  if (!kv.to_float("I1", I1)) I1 = I;
  if (!kv.to_float("I2", I2)) I2 = I;
  semitones = kv.to_float("ISEMI", Isemi);
  fase_c = fase_m = inc_c = inc_m = 0;
  A = 0;
}

void InstrumentFM::command(long cmd, long note, long vel) {
  if (cmd == 9) {
    bActive = true;
    adsr.start();
    fase_c = fase_m = 0;
    A = vel / 127.;
    double f0 = 440.0 * pow(2.0, (note - 69.0) / 12.0);
    double fc = N1 * f0, fm = N2 * f0;  // fo = fc/N1 = fm/N2
    inc_c = 2 * M_PI * fc / SamplingRate;
    inc_m = 2 * M_PI * fm / SamplingRate;
    if (semitones) {
      // Extensión de vibrato nu (semitonos) -> índice: I = fc/fm (2^(nu/12)-1)/(2^(nu/12)+1)
      double r = pow(2.0, Isemi / 12.0);
      I1 = I2 = (fc / fm) * (r - 1) / (r + 1);
    }
  }
  else if (cmd == 8) adsr.stop();
  else if (cmd == 0) adsr.end();
}

const vector<float> & InstrumentFM::synthesize() {
  if (not adsr.active()) {
    x.assign(x.size(), 0);
    bActive = false;
    return x;
  }
  else if (not bActive)
    return x;

  env.assign(env.size(), 1);
  adsr(env);   // envolvente del bloque: modula la amplitud y el índice
  for (unsigned int i = 0; i < x.size(); ++i) {
    double I = I1 + (I2 - I1) * env[i];
    x[i] = A * env[i] * sin(fase_c + I * sin(fase_m));
    fase_c += inc_c;
    fase_m += inc_m;
  }
  fase_c = fmod(fase_c, 2 * M_PI);
  fase_m = fmod(fase_m, 2 * M_PI);
  return x;
}
