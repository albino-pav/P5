#ifndef INSTRUMENT_FM_H
#define INSTRUMENT_FM_H

#include <vector>
#include <string>
#include "instrument.h"
#include "envelope_adsr.h"

namespace upc {
  class InstrumentFM: public upc::Instrument {
    EnvelopeADSR adsr;
    double fase_c, fase_m, inc_c, inc_m;
    float A, N1, N2, I1, I2, Isemi;
    bool semitones;
    std::vector<float> env;
  public:
    InstrumentFM(const std::string &param = "");
    void command(long cmd, long note, long velocity=1);
    const std::vector<float> & synthesize();
    bool is_active() const {return bActive;}
  };
}

#endif
