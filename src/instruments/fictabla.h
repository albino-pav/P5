#ifndef FICTABLA_H
#define FICTABLA_H

#include <vector>
#include <string>
#include "instrument.h"
#include "envelope_adsr.h"

namespace upc {
  class FicTabla: public upc::Instrument {
    EnvelopeADSR adsr;
    float index, step, A;
    std::vector<float> tbl;
  public:
    FicTabla(const std::string &param = "");
    void command(long cmd, long note, long velocity=1);
    const std::vector<float> & synthesize();
    bool is_active() const {return bActive;}
  };
}

#endif
