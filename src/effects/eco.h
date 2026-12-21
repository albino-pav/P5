#ifndef ECO_H
#define ECO_H

#include <vector>
#include <string>
#include "effect.h"

namespace upc {
  class Eco: public upc::Effect {
    std::vector<float> buffer;   // línea de retardo circular con la salida pasada
    unsigned int pos;
    float g, mix;
  public:
    Eco(const std::string &param = "");
    void operator()(std::vector<float> &x);
    void command(unsigned int);
  };
}

#endif
