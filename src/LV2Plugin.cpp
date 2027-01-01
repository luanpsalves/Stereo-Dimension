
#include "Chorus.h"
#include <lv2/core/lv2.h>

#include <algorithm>
#include <cstdint>
#include <new>

namespace {

constexpr const char* PLUGIN_URI =
    "https://github.com/luanpsalves/Stereo-Dimension#stereo-dimension";

enum PortIndex {
    INPUT_LEFT = 0,
    INPUT_RIGHT = 1,
    OUTPUT_LEFT = 2,
    OUTPUT_RIGHT = 3
};

struct StereoDimensionPlugin {
    sd::Chorus chorus;

    const float* inputLeft = nullptr;
    const float* inputRight = nullptr;

    float* outputLeft = nullptr;
    float* outputRight = nullptr;
};

LV2_Handle instantiate(
    const LV2_Descriptor*,
    double sampleRate,
    const char*,
    const LV2_Feature* const*
) {
    auto* plugin = new (std::nothrow) StereoDimensionPlugin();

    if (!plugin)
        return nullptr;

    plugin->chorus.prepare(sampleRate, 0);

    return static_cast<LV2_Handle>(plugin);
}

void connectPort(
    LV2_Handle instance,
    uint32_t port,
    void* data
) {
    auto* plugin =
        static_cast<StereoDimensionPlugin*>(instance);

    if (!plugin)
        return;

    switch (port) {
        case INPUT_LEFT:
            plugin->inputLeft =
                static_cast<const float*>(data);
            break;

        case INPUT_RIGHT:
            plugin->inputRight =
                static_cast<const float*>(data);
            break;

        case OUTPUT_LEFT:
            plugin->outputLeft =
                static_cast<float*>(data);
            break;

        case OUTPUT_RIGHT:
            plugin->outputRight =
                static_cast<float*>(data);
            break;
    }
}

void run(LV2_Handle instance, uint32_t sampleCount) {
    auto* plugin =
        static_cast<StereoDimensionPlugin*>(instance);

    if (!plugin)
        return;

    if (!plugin->outputLeft || !plugin->outputRight)
        return;

    if (!plugin->inputLeft || !plugin->inputRight) {
        std::fill_n(plugin->outputLeft, sampleCount, 0.0f);
        std::fill_n(plugin->outputRight, sampleCount, 0.0f);
        return;
    }

    std::copy_n(
        plugin->inputLeft,
        sampleCount,
        plugin->outputLeft
    );

    std::copy_n(
        plugin->inputRight,
        sampleCount,
        plugin->outputRight
    );

    plugin->chorus.process(
        plugin->outputLeft,
        plugin->outputRight,
        sampleCount
    );
}

void cleanup(LV2_Handle instance) {
    delete static_cast<StereoDimensionPlugin*>(instance);
}

const LV2_Descriptor descriptor = {
    PLUGIN_URI,
    instantiate,
    connectPort,
    nullptr,
    run,
    nullptr,
    cleanup,
    nullptr
};

} // namespace

extern "C" {

LV2_SYMBOL_EXPORT
const LV2_Descriptor* lv2_descriptor(uint32_t index) {
    return index == 0 ? &descriptor : nullptr;
}

}
