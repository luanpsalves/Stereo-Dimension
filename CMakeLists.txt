cmake_minimum_required(VERSION 3.16)

project(StereoDimensionDSP VERSION 0.1.0 LANGUAGES CXX)

add_library(stereo_dimension STATIC
    src/Chorus.cpp
)

target_include_directories(stereo_dimension PUBLIC
    include
)

target_compile_features(stereo_dimension PUBLIC cxx_std_17)

set_target_properties(stereo_dimension PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

# LV2 plugin
find_path(LV2_INCLUDE_DIR
    lv2/core/lv2.h
    REQUIRED
)

add_library(stereo_dimension_lv2 MODULE
    src/LV2Plugin.cpp
)

target_include_directories(stereo_dimension_lv2 PRIVATE
    ${LV2_INCLUDE_DIR}
)

target_link_libraries(stereo_dimension_lv2
    PRIVATE stereo_dimension
)

set_target_properties(stereo_dimension_lv2 PROPERTIES
    PREFIX ""
    OUTPUT_NAME "stereo_dimension"
    SUFFIX ".so"
)

# Tests
option(STEREO_DIMENSION_BUILD_TESTS "Build DSP tests" ON)

if(STEREO_DIMENSION_BUILD_TESTS)
    enable_testing()

    add_executable(stereo_dimension_smoke
        tests/smoke.cpp
    )

    target_link_libraries(stereo_dimension_smoke
        PRIVATE stereo_dimension
    )

    add_test(
        NAME stereo_dimension_smoke
        COMMAND stereo_dimension_smoke
    )
endif()