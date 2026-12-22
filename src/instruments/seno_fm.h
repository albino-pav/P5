#ifndef SENO_FM
#define SENO_FM

#include <vector>
#include <string>
#include "instrument.h"
#include "envelope_adsr.h"

namespace upc {
  class SenoFM: public upc::Instrument {
    EnvelopeADSR adsr;
    float I, I_peak, N1, N2, curve;
    double beta0 = 0, beta1 = 0;
    double modStep = 0;
    double modPhase = 0;

    double phase = 0;
    double step = 0;
	float A;

  public:
    SenoFM(const std::string &param = "");
    void command(long cmd, long note, long velocity=1);
    const std::vector<float> & synthesize();
    bool is_active() const {return bActive;}
  };
}

#endif
