#ifndef SENO_VIBRATO
#define SENO_VIBRATO

#include <vector>
#include <string>
#include "instrument.h"
#include "envelope_adsr.h"

namespace upc {
  class SenoVibrato: public upc::Instrument {
    EnvelopeADSR adsr;
    float fm, I;
    double modPhase = 0;

    double phase = 0;
    double step = 0;
	float A;

  public:
    SenoVibrato(const std::string &param = "");
    void command(long cmd, long note, long velocity=1);
    const std::vector<float> & synthesize();
    bool is_active() const {return bActive;}
  };
}

#endif
