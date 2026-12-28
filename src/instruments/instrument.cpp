#include <iostream>
#include "instrument_dumb.h"
#include "seno.h"
#include "fm.h"



/*
  \DONE For each new instrument:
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
    /** \DONE Registro del instrumento Seno */
    else if (name == "Seno") {
      pInst = (Instrument *) new Seno(parameters);
    }
    /** \DONE Registro del instrumento FM */
    else if (name == "FM") {
      pInst = (Instrument *) new FM(parameters);
    }
    return pInst;
  }
}
