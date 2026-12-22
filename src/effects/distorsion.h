#ifndef DISTORSION_H
#define DISTORSION_H

#include <vector>
#include <string>
#include "effect.h"

namespace upc {
    class Distorsion : public Effect {
        float G;

    public:
        Distorsion(const std::string &param = "");
        void operator()(std::vector<float> &x);
        void command(unsigned int);
    };
}

#endif
