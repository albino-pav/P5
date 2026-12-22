#include <cmath>
#include "distorsion.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

Distorsion::Distorsion(const string &param) {
    KeyValue kv(param);

    if (!kv.to_float("G", G) || G < 1)
        G = 5;
}

void Distorsion::command(unsigned int) {
}

void Distorsion::operator()(vector<float> &x) {
    for (unsigned int i = 0; i < x.size(); ++i) {
        x[i] = tanh(G * x[i]) / tanh(G);
    }
}
