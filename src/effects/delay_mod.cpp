#include <cmath>
#include <algorithm>
#include "delay_mod.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

static const float Fs = 44100;

DelayMod::DelayMod(const string &param, bool flanger) {
    KeyValue kv(param);

    if (!kv.to_float("fm", fm) || !isfinite(fm) || fm <= 0)
        fm = flanger ? 0.3f : 0.8f;

    if (!kv.to_float("delay", delay) || !isfinite(delay) ||
        delay <= 0 || delay > 100)
        delay = flanger ? 3.0f : 20.0f;

    if (!kv.to_float("depth", depth) || !isfinite(depth) ||
        depth < 0 || depth >= delay)
        depth = delay * 0.3f;

    if (!kv.to_float("mix", mix) || !isfinite(mix) ||
        mix < 0 || mix > 1)
        mix = 0.5f;

    if (!kv.to_float("feedback", feedback) ||
        !isfinite(feedback) || fabs(feedback) >= 1)
        feedback = flanger ? 0.3f : 0.0f;

    buffer.resize(ceil((delay + depth) * Fs / 1000) + 2, 0);
}

void DelayMod::command(unsigned int comm) {
    if (comm == 1) {
        phase = 0;
        pos = 0;
        fill(buffer.begin(), buffer.end(), 0);
    }
}

void DelayMod::operator()(vector<float> &x) {
    for (unsigned int i = 0; i < x.size(); ++i) {
        double d = (delay + depth * sin(phase)) * Fs / 1000;
        d = max(1.0, d);

        double read = pos - d;
        if (read < 0)
            read += buffer.size();

        unsigned int k0 = (unsigned int) read;
        unsigned int k1 = (k0 + 1) % buffer.size();

        float alpha = read - k0;
        float delayed = (1 - alpha) * buffer[k0]
                        + alpha * buffer[k1];

        float input = x[i];

        buffer[pos] = input + feedback * delayed;
        x[i] = (1 - mix) * input + mix * delayed;

        pos = (pos + 1) % buffer.size();
        phase = fmod(phase + 2 * M_PI * fm / Fs, 2 * M_PI);
    }
}
