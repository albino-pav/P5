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

  /*
    You can use the class keyvalue to parse "param" and configure your instrument.
    Take a Look at keyvalue.h
  */
  KeyValue kv(param);
  int N;

 if (!kv.to_int("N", N) || N < 2)
    N = 40; //default value

  //Create a tbl with one period of a sinusoidal wave
  tbl.resize(N);
  float phase = 0, step = 2 * M_PI /(float) N;
  index = 0;
  for (int i=0; i < N ; ++i) {
    tbl[i] = sin(phase);
    phase += step;
  }
}


void Seno::command(long cmd, long note, long vel) {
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


const vector<float> & Seno::synthesize() {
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
