#include <math.h>
#include "distorsion.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

// Overdrive: saturación suave con tanh (normalizada) y recorte duro opcional
Distorsion::Distorsion(const std::string &param) {
  KeyValue kv(param);
  if (!kv.to_float("G", G)) G = 5;
  if (!kv.to_float("clip", clip)) clip = 1;
}

void Distorsion::operator()(std::vector<float> &x) {
  float norm = tanh(G);
  for (unsigned int i = 0; i < x.size(); i++) {
    float y = tanh(G * x[i]) / norm;
    if (y > clip) y = clip;
    else if (y < -clip) y = -clip;
    x[i] = y;
  }
}
