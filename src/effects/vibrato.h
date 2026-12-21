#ifndef VIBRATO_H
#define VIBRATO_H

#include <vector>
#include <string>
#include "effect.h"

namespace upc {
  class Vibrato: public upc::Effect {
    private:
      double fase_mod, inc_fase_mod;
      std::vector<float> buffer;   // línea de retardo circular con las últimas muestras de entrada
      unsigned int pos;            // posición de escritura en el buffer
      float fm, I, dmax;
    public:
      Vibrato(const std::string &param = "");
      void operator()(std::vector<float> &x);
      void command(unsigned int);
  };
}

#endif
