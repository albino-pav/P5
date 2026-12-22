#include <iostream>
#include <math.h>
#include "sampler.h"
#include "keyvalue.h"
#include "wavfile_mono.h"

#include <stdlib.h>

using namespace upc;
using namespace std;

Sampler::Sampler(const std::string &param)
  : adsr(SamplingRate, param) {

    bActive = false;
    x.resize(BSIZE);

    KeyValue kv(param);
    string file_name = kv("file");

    if (file_name.empty()) {
        cerr << "Error: missing file parameter" << endl;
        throw -1;
    }

    unsigned int fm;

    if (readwav_mono(file_name, fm, tbl) < 0 || tbl.size() < 2) {
        cerr << "Error reading WAV file: " << file_name << endl;
        throw -1;
    }

    index = 0;
    phase = 0;
    step = 0;
}


void Sampler::command(long cmd, long note, long vel) {
    if (cmd == 9) {
        bActive = true;
        index = 0;
        A = vel / 127.0f;
        adsr.start();
    }
}

const vector<float> & Sampler::synthesize() {
    if (!bActive || index >= tbl.size()) {
        x.assign(x.size(), 0);
        bActive = false;
        adsr.end();
        return x;
    }

    for (unsigned int i = 0; i < x.size(); ++i) {
        if (index < tbl.size()) {
            x[i] = A * tbl[index++];
        }
        else {
            x[i] = 0;
        }
    }

    if (index >= tbl.size()) {
        adsr.end();
    }

    return x;
}
