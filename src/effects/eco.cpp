#include <math.h>
#include "eco.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

static float SamplingRate = 44100;

// Eco con realimentación: y[n] = x[n] + g y[n-D];  salida = x[n] + mix (y[n] - x[n])
Eco::Eco(const std::string &param) {
  KeyValue kv(param);
  float delay;
  if (!kv.to_float("delay", delay)) delay = 0.3;   // segundos entre repeticiones
  if (!kv.to_float("g", g)) g = 0.4;               // cada repetición, g veces más flojo
  if (!kv.to_float("mix", mix)) mix = 1;
  if (g >= 1) g = 0.9;                              // con g >= 1 se haría inestable
  buffer.assign((unsigned int) (delay * SamplingRate + 0.5), 0);
  pos = 0;
}

void Eco::command(unsigned int cmd) {
  if (cmd == 1) {   // al activarlo empezamos sin ecos pendientes
    buffer.assign(buffer.size(), 0);
    pos = 0;
  }
}

void Eco::operator()(std::vector<float> &x) {
  for (unsigned int i = 0; i < x.size(); i++) {
    float y = x[i] + g * buffer[pos];
    buffer[pos] = y;
    if (++pos == buffer.size()) pos = 0;
    x[i] += mix * (y - x[i]);
  }
}
