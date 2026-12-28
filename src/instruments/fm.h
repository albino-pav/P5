#ifndef FM_H
#define FM_H

#include <vector>
#include <string>
#include "instrument.h"
#include "envelope_adsr.h"

namespace upc {
  /**
   * \DONE Clase FM: instrumento basado en síntesis por Modulación de Frecuencia (Chowning, 1973)
   * configurable mediante los parámetros N1, N2 e I (expresado en semitonos).
   */
  class FM: public upc::Instrument {
    EnvelopeADSR adsr;
    float N1;             /// Relación de la portadora: fc = N1 * f0
    float N2;             /// Relación de la moduladora: fm = N2 * f0
    float I_semitones;    /// Índice de modulación expresado en semitonos
    float I_rad;          /// Índice de modulación equivalente en radianes: (N1/N2)*(2^(I/12) - 1)
    float A;              /// Amplitud de la nota (normalizada a partir de velocity)
    double phase_c;       /// Fase acumulada de la portadora
    double phase_m;       /// Fase acumulada de la moduladora
    double inc_phase_c;   /// Incremento de fase por muestra de la portadora
    double inc_phase_m;   /// Incremento de fase por muestra de la moduladora
  public:
    FM(const std::string &param = "");
    void command(long cmd, long note, long velocity = 1);
    const std::vector<float> & synthesize();
    bool is_active() const { return bActive; }
  };
}

#endif
