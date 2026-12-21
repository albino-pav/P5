#include <iostream>
#include <math.h>
#include "fictabla.h"
#include "keyvalue.h"
#include "wavfile_mono.h"

using namespace upc;
using namespace std;

// Síntesis por tabla leída de un fichero WAVE que contiene un único periodo.
FicTabla::FicTabla(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);

  KeyValue kv(param);
  string file_name = kv("file");
  unsigned int fm;
  if (readwav_mono(file_name, fm, tbl) < 0 or tbl.empty()) {
    cerr << "FicTabla: no se puede leer la tabla 'file=" << file_name << "'" << endl;
    throw -1;
  }
  index = step = A = 0;
}

void FicTabla::command(long cmd, long note, long vel) {
  if (cmd == 9) {
    bActive = true;
    adsr.start();
    index = 0;
    A = vel / 127.;
    double f0 = 440.0 * pow(2.0, (note - 69.0) / 12.0);
    step = tbl.size() * f0 / SamplingRate;   // la tabla contiene un único periodo
  }
  else if (cmd == 8) {
    adsr.stop();
  }
  else if (cmd == 0) {
    adsr.end();
  }
}

const vector<float> & FicTabla::synthesize() {
  if (not adsr.active()) {
    x.assign(x.size(), 0);
    bActive = false;
    return x;
  }
  else if (not bActive)
    return x;

  const unsigned int N = tbl.size();
  for (unsigned int i = 0; i < x.size(); ++i) {
    unsigned int i0 = (unsigned int) index;
    unsigned int i1 = (i0 + 1) % N;
    float frac = index - i0;
    x[i] = A * ((1 - frac) * tbl[i0] + frac * tbl[i1]);
    index += step;
    while (index >= N) index -= N;
  }
  adsr(x);
  return x;
}
