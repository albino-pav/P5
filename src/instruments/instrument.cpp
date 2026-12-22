#include <iostream>
#include "instrument_dumb.h"
#include "seno.h"
#include "seno_vibrato.h"
#include "seno_fm.h"
#include "fic_tabla.h"
#include "sampler.h"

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
    else if (name == "SenoVibrato") {
        pInst = (Instrument *) new SenoVibrato(parameters);
    }
    else if (name == "SenoFM") {
        pInst = (Instrument *) new SenoFM(parameters);
    }
    else if (name == "FicTabla") {
        pInst = (Instrument *) new FicTabla(parameters);
    }
    else if (name == "Sampler") {
        pInst = (Instrument *) new Sampler(parameters);
    }
    return pInst;
  }
}
