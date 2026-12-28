#ifndef SENO_H
#define SENO_H

#include <vector>
#include <string>
#include "instrument.h"
#include "envelope_adsr.h"

namespace upc {
  /**
   * \DONE Clase Seno: instrumento basado en síntesis por tabla sinusoidal
   * con control de frecuencia fundamental (pitch) e interpolación lineal.
   */
  class Seno: public upc::Instrument {
    EnvelopeADSR adsr;
    float index;          /// Índice real actual para recorrer la tabla con continuidad de fase
    float step;           /// Incremento de índice por muestra según la frecuencia fundamental f0
    float A;              /// Amplitud de la nota (normalizada a partir de velocity)
    std::vector<float> tbl; /// Tabla con un periodo completo de la señal sinusoidal
  public:
    Seno(const std::string &param = "");
    void command(long cmd, long note, long velocity = 1);
    const std::vector<float> & synthesize();
    bool is_active() const { return bActive; }
  };
}

#endif
