cmake_minimum_required(VERSION 3.16)

project(StereoDimensionDSP VERSION 0.1.0 LANGUAGES CXX)

include(GNUInstallDirs)

add_library(stereo_dimension STATIC
    src/Chorus.cpp
)

target_include_directories(stereo_dimension PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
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

# Install a complete LV2 bundle for desktop hosts.
install(TARGETS stereo_dimension_lv2
    LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}/lv2/stereo-dimension.lv2"
)
install(FILES
    lv2/stereo-dimension.lv2/manifest.ttl
    lv2/stereo-dimension.lv2/stereo-dimension.ttl
    DESTINATION "${CMAKE_INSTALL_LIBDIR}/lv2/stereo-dimension.lv2"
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

    add_executable(stereo_dimension_regression
        tests/dsp_regression.cpp
    )

    target_link_libraries(stereo_dimension_regression
        PRIVATE stereo_dimension
    )

    add_test(
        NAME stereo_dimension_regression
        COMMAND stereo_dimension_regression
    )
endif()
