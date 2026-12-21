#ifndef SENO_VIBRATO_H
#define SENO_VIBRATO_H

#include <vector>
#include <string>
#include "instrument.h"
#include "envelope_adsr.h"

namespace upc {
  class SenoVibrato: public upc::Instrument {
    EnvelopeADSR adsr;
    double index, step0, fase_m, inc_m;
    float A, fm, I;
    std::vector<float> tbl;
  public:
    SenoVibrato(const std::string &param = "");
    void command(long cmd, long note, long velocity=1);
    const std::vector<float> & synthesize();
    bool is_active() const {return bActive;}
  };
}

#endif
