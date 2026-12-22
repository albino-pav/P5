#include <iostream>
#include <math.h>
#include "fic_tabla.h"
#include "keyvalue.h"
#include "wavfile_mono.h"

#include <stdlib.h>

using namespace upc;
using namespace std;

FicTabla::FicTabla(const std::string &param)
  : adsr(SamplingRate, param) {

    bActive = false;
    x.resize(BSIZE);

    KeyValue kv(param);
    string file_name = kv("file");

    if (file_name.empty()) {
        cerr << "Error: missing file parameter" << endl;
        throw -1;
    }

    unsigned int fm;

    if (readwav_mono(file_name, fm, tbl) < 0 || tbl.size() < 2) {
        cerr << "Error reading WAV file: " << file_name << endl;
        throw -1;
    }

    index = 0;
    phase = 0;
    step = 0;
}


void FicTabla::command(long cmd, long note, long vel) {
  if (cmd == 9) {		//'Key' pressed: attack begins
    bActive = true;
    float f0 = 440 * pow(2,(note - 69.)/12.);
    this->step = this->tbl.size()*f0/SamplingRate;
    this->phase = 0;
    adsr.start();
	A = vel / 127.;
  }
  else if (cmd == 8) {	//'Key' released: sustain ends, release begins
    adsr.stop();
  }
  else if (cmd == 0) {	//Sound extinguished without waiting for release to end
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

  for (unsigned int i = 0; i < x.size(); ++i) {
    // Linear interpolation between consecutive samples
    unsigned int k0 = (unsigned int) this->phase;
    unsigned int k1 = (k0 + 1) % tbl.size();

    float alpha = this->phase - k0;

    x[i] = A * ((1.0f - alpha) * tbl[k0] + alpha * tbl[k1]);

    // Update phase and preserve continuity
    this->phase += this->step;

    while (this->phase >= tbl.size()) {
        this->phase -= tbl.size();
    }
}
  adsr(x); //apply envelope to x and update internal status of ADSR

  return x;
}
