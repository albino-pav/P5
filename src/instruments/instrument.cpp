#include <iostream>
#include "instrument_dumb.h"
#include "seno.h"
#include "fictabla.h"
#include "sampler.h"
#include "seno_vibrato.h"
#include "instrument_fm.h"

/*
  For each new instrument:
  - Add the header in this file
  - Add the call to the constructor in get_instrument() (also in this file)
  - Add the source file to src/meson.build
*/

using namespace std;

namespace upc {
  Instrument * get_instrument(const string &name,
			      const string &parameters) {
    Instrument * pInst = 0;
    //    cout << name << ": " << parameters << endl;
    if (name == "InstrumentDumb") {
      pInst = (Instrument *) new InstrumentDumb(parameters);
    }
    else if (name == "Seno") {
      pInst = (Instrument *) new Seno(parameters);
    }
    else if (name == "FicTabla") {
      pInst = (Instrument *) new FicTabla(parameters);
    }
    else if (name == "Sampler") {
      pInst = (Instrument *) new Sampler(parameters);
    }
    else if (name == "SenoVibrato") {
      pInst = (Instrument *) new SenoVibrato(parameters);
    }
    else if (name == "InstrumentFM") {
      pInst = (Instrument *) new InstrumentFM(parameters);
    }
    return pInst;
  }
}
