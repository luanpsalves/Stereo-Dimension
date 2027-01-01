#pragma once

#include <cstddef>
#include <vector>

namespace sd {

struct Parameters {
    float speedHz = 0.8f;
    float depth = 0.55f;
    float fxLevel = 0.35f;
    float tone = 0.65f;
    float stereoWidth = 0.8f;
};

class Chorus {
public:
    void prepare(double sampleRate, std::size_t maxBlockSize);
    void reset();

    void setParameters(const Parameters& p);

    const Parameters& parameters() const noexcept {
        return target_;
    }

    void process(
        float* left,
        float* right,
        std::size_t frameCount
    ) noexcept;

private:
    float readDelay(
        const std::vector<float>& buffer,
        float delaySamples
    ) const noexcept;

    float toneFilter(
        float input,
        float& state,
        float coefficient
    ) const noexcept;

    static float clamp01(float x) noexcept;

    double sampleRate_ = 48000.0;

    std::vector<float> delayL_;
    std::vector<float> delayR_;

    std::size_t writeIndex_ = 0;
    double phase_ = 0.0;

    Parameters target_{};
    Parameters current_{};

    float toneStateL_ = 0.0f;
    float toneStateR_ = 0.0f;
};

} // namespace sd