#include <iostream>
#include <math.h>
#include "sampler.h"
#include "keyvalue.h"
#include "wavfile_mono.h"

using namespace upc;
using namespace std;

// Reproduce una grabación completa (percusiones): no depende del pitch ni del NoteOff.
Sampler::Sampler(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);

  KeyValue kv(param);
  string file_name = kv("file");
  unsigned int fm;
  if (readwav_mono(file_name, fm, tbl) < 0 or tbl.empty()) {
    cerr << "Sampler: no se puede leer 'file=" << file_name << "'" << endl;
    throw -1;
  }
  index = step = A = 0;
}

void Sampler::command(long cmd, long note, long vel) {
  if (cmd == 9) {
    bActive = true;
    adsr.start();
    index = 0;          // incremento de fase = 1: la tabla se recorre muestra a muestra
    A = vel / 127.;
  }
  // NoteOff (8) y EndNote (0) no tienen efecto: la nota acaba con la tabla.
}

const vector<float> & Sampler::synthesize() {
  if (not bActive) {
    x.assign(x.size(), 0);
    return x;
  }
  for (unsigned int i = 0; i < x.size(); ++i) {
    if (index < tbl.size())
      x[i] = A * tbl[(unsigned int) index++];
    else
      x[i] = 0;
  }
  adsr(x);
  if (index >= tbl.size()) {
    adsr.end();
    bActive = false;
  }
  return x;
}
