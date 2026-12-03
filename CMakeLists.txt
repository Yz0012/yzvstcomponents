cmake_minimum_required(VERSION 3.14)
project(yzvstcomponents LANGUAGES CXX)

add_library(yzvstcomponents STATIC
	src/components/waveformview/lfowaveform.cpp
	src/components/waveformview/waveformcontainer.cpp
	src/components/waveformview/waveformdetector.cpp
	src/components/waveformview/waveformview.cpp
	src/components/waveformview/lfowaveformwithrmscolor.cpp
)
add_library(yzvstcomponents::yzvstcomponents ALIAS yzvstcomponents)

target_include_directories(yzvstcomponents PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(yzvstcomponents
    PUBLIC
        vstgui_support
)

target_compile_features(yzaudiolib PUBLIC cxx_std_17)