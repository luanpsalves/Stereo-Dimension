#include "Chorus.h"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

namespace {

bool allFinite(const std::vector<float>& values) {
    for (float value : values) {
        if (!std::isfinite(value)) return false;
    }
    return true;
}

bool allNearZero(const std::vector<float>& values) {
    for (float value : values) {
        if (std::fabs(value) > 1.0e-7f) return false;
    }
    return true;
}

} // namespace

int main() {
    sd::Chorus chorus;
    chorus.prepare(48000.0, 512);

    // Public parameter values must be clamped before reaching the DSP loop.
    sd::Parameters parameters;
    parameters.speedHz = 99.0f;
    parameters.depth = -1.0f;
    parameters.fxLevel = 2.0f;
    parameters.tone = 3.0f;
    parameters.stereoWidth = -2.0f;
    chorus.setParameters(parameters);

    const auto& clamped = chorus.parameters();
    if (clamped.speedHz != 8.0f) return 1;
    if (clamped.depth != 0.0f) return 2;
    if (clamped.fxLevel != 1.0f) return 3;
    if (clamped.tone != 1.0f) return 4;
    if (clamped.stereoWidth != 0.0f) return 5;

    // Exercise repeated blocks with an impulse and verify stable finite output.
    constexpr std::size_t blockSize = 512;
    constexpr std::size_t blockCount = 16;
    std::vector<float> left(blockSize, 0.0f);
    std::vector<float> right(blockSize, 0.0f);

    left[0] = 0.5f;
    right[0] = -0.5f;

    float peak = 0.0f;
    for (std::size_t block = 0; block < blockCount; ++block) {
        chorus.process(left.data(), right.data(), blockSize);
        if (!allFinite(left) || !allFinite(right)) return 6;

        for (float value : left) peak = std::fmax(peak, std::fabs(value));
        for (float value : right) peak = std::fmax(peak, std::fabs(value));

        std::fill(left.begin(), left.end(), 0.0f);
        std::fill(right.begin(), right.end(), 0.0f);
    }

    if (peak < 1.0e-4f) return 7;

    // Reset must clear delay and filter history.
    chorus.reset();
    std::fill(left.begin(), left.end(), 0.0f);
    std::fill(right.begin(), right.end(), 0.0f);
    chorus.process(left.data(), right.data(), blockSize);

    if (!allNearZero(left) || !allNearZero(right)) return 8;

    // Null buffers and zero frames are valid no-op calls.
    chorus.process(nullptr, right.data(), blockSize);
    chorus.process(left.data(), right.data(), 0);

    return 0;
}
