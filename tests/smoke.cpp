#include "Chorus.h"
#include <cmath>
#include <vector>

int main() {
    sd::Chorus chorus;

    chorus.prepare(48000.0, 256);

    sd::Parameters p;
    p.speedHz = 0.9f;
    p.depth = 0.6f;
    p.fxLevel = 0.4f;
    p.tone = 0.7f;
    p.stereoWidth = 0.8f;

    chorus.setParameters(p);

    std::vector<float> left(256, 0.0f);
    std::vector<float> right(256, 0.0f);

    left[0] = right[0] = 0.5f;

    for (int block = 0; block < 20; ++block) {
        chorus.process(
            left.data(),
            right.data(),
            left.size()
        );
    }

    for (float x : left) {
        if (!std::isfinite(x)) return 1;
    }

    for (float x : right) {
        if (!std::isfinite(x)) return 2;
    }

    return 0;
}