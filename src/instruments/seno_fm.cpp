#include <cmath>
#include <algorithm>
#include "seno_fm.h"
#include "keyvalue.h"

using namespace upc;
using namespace std;

SenoFM::SenoFM(const string &param)
    : adsr(SamplingRate, param) {

    bActive = false;
    x.resize(BSIZE);

    KeyValue kv(param);

    if (!kv.to_float("N1", N1) || !isfinite(N1) || N1 <= 0)
        N1 = 1;

    if (!kv.to_float("N2", N2) || !isfinite(N2) || N2 <= 0)
        N2 = 1;

    if (!kv.to_float("I", I) || !isfinite(I) || I < 0 || I > 96)
        I = 0.5;

    if (!kv.to_float("I_peak", I_peak) ||
        !isfinite(I_peak) || I_peak < 0 || I_peak > 96)
        I_peak = I;

    if (!kv.to_float("ENV_CURVE", curve) ||
        !isfinite(curve) || curve < 0 || curve > 20)
        curve = 0;
}

void SenoFM::command(long cmd, long note, long vel) {
    if (cmd == 9) {
        bActive = true;

        double f0 = 440.0 * pow(2.0, (note - 69.0) / 12.0);
        double fc = N1 * f0;
        double fm = N2 * f0;

        step = 2.0 * M_PI * fc / SamplingRate;
        modStep = 2.0 * M_PI * fm / SamplingRate;

        beta0 = fc / fm * (pow(2.0, I / 12.0) - 1.0);
        beta1 = fc / fm * (pow(2.0, I_peak / 12.0) - 1.0);

        phase = 0;
        modPhase = 0;
        A = vel / 127.0f;

        adsr.start();
    }
    else if (cmd == 8) {
        adsr.stop();
    }
    else if (cmd == 0) {
        adsr.end();
    }
}

const vector<float> & SenoFM::synthesize() {
    if (!adsr.active() || !bActive) {
        x.assign(x.size(), 0);
        bActive = false;
        return x;
    }

    x.assign(x.size(), 1.0f);
    adsr(x);

    for (unsigned int i = 0; i < x.size(); ++i) {
        double env = max(0.0, min(1.0, double(x[i])));

        if (curve > 0)
            env = expm1(curve * env) / expm1(curve);

        double beta = beta0 + (beta1 - beta0) * env;

        x[i] = A * env * sin(phase);

        double nextMod = modPhase + modStep;

        phase += step + beta * (sin(nextMod) - sin(modPhase));

        phase = remainder(phase, 2.0 * M_PI);
        modPhase = remainder(nextMod, 2.0 * M_PI);
    }

    return x;
}
