#ifndef DELAY_MOD_H
#define DELAY_MOD_H

#include <vector>
#include <string>
#include "effect.h"

namespace upc {
    class DelayMod : public Effect {
        std::vector<float> buffer;
        unsigned int pos = 0;
        double phase = 0;
        float fm, delay, depth, mix, feedback;

    public:
        DelayMod(const std::string &param, bool flanger);
        void operator()(std::vector<float> &x);
        void command(unsigned int);
    };
}

#endif
