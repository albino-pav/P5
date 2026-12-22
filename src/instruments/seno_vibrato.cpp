#include <iostream>
#include <math.h>
#include "seno_vibrato.h"
#include "keyvalue.h"

#include <stdlib.h>

using namespace upc;
using namespace std;

SenoVibrato::SenoVibrato(const std::string &param)
  : adsr(SamplingRate, param) {
  bActive = false;
  x.resize(BSIZE);

  /*
    You can use the class keyvalue to parse "param" and configure your instrument.
    Take a Look at keyvalue.h
  */
  KeyValue kv(param);
    if (!kv.to_float("fm", fm) || !isfinite(fm) || fm <= 0) fm = 8;
    if (!kv.to_float("I", I) || !isfinite(I) || I < 0) I = 0.5;

}


void SenoVibrato::command(long cmd, long note, long vel) {
  if (cmd == 9) {		//'Key' pressed: attack begins
    bActive = true;
    float f0 = 440 * pow(2,(note - 69.)/12.);
    this->step = 2.0 * M_PI * f0 / SamplingRate;
    this->phase = 0;
    modPhase = 0;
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


const vector<float> & SenoVibrato::synthesize() {
  if (not adsr.active()) {
    x.assign(x.size(), 0);
    bActive = false;
    return x;
  }
  else if (not bActive)
    return x;

  for (unsigned int i=0; i<x.size(); ++i) {
    x[i] = A * sin(this->phase + I * sin(modPhase));
    this->phase += this->step;
    modPhase = fmod(modPhase + 2 * M_PI * fm / SamplingRate, 2 * M_PI);
    while(this->phase >= 2.0 * M_PI){
      this->phase -= 2.0 * M_PI;
    }
  }
  adsr(x); //apply envelope to x and update internal status of ADSR

  return x;
}
