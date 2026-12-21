#include <math.h>
#include "vibrato.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

static float SamplingRate = 44100;

/*
  Vibrato con buffer (línea de retardo variable): y[n] = x[n - d(n)].
  La salida lee la entrada a un ritmo 1 - d'(n): cuando el retardo crece la lectura va más lenta
  que la escritura (el pitch baja) y cuando decrece va más rápida (el pitch sube). Las muestras que la
  salida aún no ha leído se guardan en el buffer, por eso nunca nos quedamos sin muestras.
  Queremos un ritmo 1 - I sin(2 pi fm n/fs), así que d'(n) = I sin(.) y
      d(n) = I/w (1 - cos(w n)) >= 0,  w = 2 pi fm/fs   (siempre causal)
*/
Vibrato::Vibrato(const std::string &param) {
  KeyValue kv(param);

  // I: bajada máxima del pitch en semitonos (como en el código original)
  if (!kv.to_float("I", I)) I = 1;
  I = 1. - pow(2, -I / 12.);
  if (!kv.to_float("fm", fm)) fm = 10;

  inc_fase_mod = 2 * M_PI * fm / SamplingRate;
  dmax = 2 * I / inc_fase_mod;                     // retardo máximo en muestras
  buffer.assign((unsigned int) dmax + 4, 0);
  pos = 0;
  fase_mod = 0;
}

void Vibrato::command(unsigned int cmd) {
  if (cmd == 1) {          // al activarlo: retardo 0 y buffer vacío (sin clics)
    fase_mod = 0;
    buffer.assign(buffer.size(), 0);
    pos = 0;
  }
}

void Vibrato::operator()(std::vector<float> &x) {
  const unsigned int L = buffer.size();
  for (unsigned int i = 0; i < x.size(); i++) {
    buffer[pos] = x[i];
    float d = I / inc_fase_mod * (1 - cos(fase_mod));
    // leemos d muestras atrás, con interpolación lineal entre las dos más cercanas
    float r = pos + L - d;
    unsigned int k = (unsigned int) r;
    float frac = r - k;
    x[i] = (1 - frac) * buffer[k % L] + frac * buffer[(k + 1) % L];
    if (++pos == L) pos = 0;
    fase_mod += inc_fase_mod;
    if (fase_mod > 2 * M_PI) fase_mod -= 2 * M_PI;
  }
}
