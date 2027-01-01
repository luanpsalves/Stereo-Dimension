
#include "Chorus.h"
#include <algorithm>
#include <cmath>

namespace sd {

namespace {
constexpr double PI = 3.14159265358979323846;
constexpr float BASE_DELAY_MS = 18.0f;
constexpr float MAX_MODULATION_MS = 7.0f;
}

float Chorus::clamp01(float x) noexcept {
    return std::max(0.0f, std::min(1.0f, x));
}

void Chorus::prepare(double sampleRate, std::size_t) {
    sampleRate_ = sampleRate >= 8000.0 ? sampleRate : 48000.0;

    const auto size =
        static_cast<std::size_t>(sampleRate_ * 0.040) + 8;

    delayL_.assign(size, 0.0f);
    delayR_.assign(size, 0.0f);

    reset();
}

void Chorus::reset() {
    std::fill(delayL_.begin(), delayL_.end(), 0.0f);
    std::fill(delayR_.begin(), delayR_.end(), 0.0f);

    writeIndex_ = 0;
    phase_ = 0.0;
    toneStateL_ = 0.0f;
    toneStateR_ = 0.0f;
}

void Chorus::setParameters(const Parameters& p) {
    target_.speedHz = std::clamp(p.speedHz, 0.1f, 8.0f);
    target_.depth = clamp01(p.depth);
    target_.fxLevel = clamp01(p.fxLevel);
    target_.tone = clamp01(p.tone);
    target_.stereoWidth = clamp01(p.stereoWidth);
}

float Chorus::readDelay(
    const std::vector<float>& buffer,
    float delaySamples
) const noexcept {
    if (buffer.empty()) return 0.0f;

    const float size = static_cast<float>(buffer.size());

    float position =
        static_cast<float>(writeIndex_) - delaySamples;

    while (position < 0.0f) position += size;
    while (position >= size) position -= size;

    const auto index = static_cast<std::size_t>(position);
    const auto next = (index + 1) % buffer.size();

    const float fraction =
        position - static_cast<float>(index);

    return buffer[index] +
        (buffer[next] - buffer[index]) * fraction;
}

float Chorus::toneFilter(
    float input,
    float& state,
    float coefficient
) const noexcept {
    state += coefficient * (input - state);
    return state;
}

void Chorus::process(
    float* left,
    float* right,
    std::size_t frames
) noexcept {
    if (!left || !right || delayL_.empty()) return;

    constexpr float smoothing = 0.0015f;
    const float twoPi = static_cast<float>(2.0 * PI);

    for (std::size_t i = 0; i < frames; ++i) {
        current_.speedHz += smoothing *
            (target_.speedHz - current_.speedHz);

        current_.depth += smoothing *
            (target_.depth - current_.depth);

        current_.fxLevel += smoothing *
            (target_.fxLevel - current_.fxLevel);

        current_.tone += smoothing *
            (target_.tone - current_.tone);

        current_.stereoWidth += smoothing *
            (target_.stereoWidth - current_.stereoWidth);

        const float dryL = left[i];
        const float dryR = right[i];

        const float lfoL =
            0.5f + 0.5f * std::sin(static_cast<float>(phase_));

        const float rightPhase =
            static_cast<float>(phase_) +
            PI * current_.stereoWidth;

        const float lfoR =
            0.5f + 0.5f * std::sin(rightPhase);

        const float modulation =
            current_.depth * MAX_MODULATION_MS;

        const float delayL =
            (BASE_DELAY_MS +
            modulation * (2.0f * lfoL - 1.0f))
            * 0.001f * static_cast<float>(sampleRate_);

        const float delayR =
            (BASE_DELAY_MS +
            modulation * (2.0f * lfoR - 1.0f))
            * 0.001f * static_cast<float>(sampleRate_);

        delayL_[writeIndex_] = dryL;
        delayR_[writeIndex_] = dryR;

        float wetL = readDelay(delayL_, delayL);
        float wetR = readDelay(delayR_, delayR);

        const float cutoff =
            700.0f + current_.tone * 12500.0f;

        const float coefficient =
            1.0f - std::exp(
                -twoPi * cutoff /
                static_cast<float>(sampleRate_)
            );

        wetL = toneFilter(wetL, toneStateL_, coefficient);
        wetR = toneFilter(wetR, toneStateR_, coefficient);

        const float mix = current_.fxLevel;

        left[i] = dryL * (1.0f - mix) + wetL * mix;
        right[i] = dryR * (1.0f - mix) + wetR * mix;

        writeIndex_ = (writeIndex_ + 1) % delayL_.size();

        phase_ +=
            twoPi * current_.speedHz /
            static_cast<float>(sampleRate_);

        if (phase_ >= twoPi) phase_ -= twoPi;
    }
}

} // namespace sd
