cmake_minimum_required(VERSION 3.14)
project(yzvstcomponents LANGUAGES CXX)

add_library(yzvstcomponents STATIC
	src/yzvstcomponents/lfowaveformview/lfowaveform.cpp
	src/yzvstcomponents/lfowaveformview/waveformcontainer.cpp
	src/yzvstcomponents/lfowaveformview/waveformdetector.cpp
	src/yzvstcomponents/lfowaveformview/waveformview.cpp
	src/yzvstcomponents/lfowaveformview/lfowaveformwithcolor.cpp
	src/yzvstcomponents/lfowaveformview/waveformdatablock/getwaveformdata.cpp
	src/yzvstcomponents/lfowaveformview/waveformdatablock/getwaveformdatawithrms.cpp
	src/yzvstcomponents/lfowaveformview/waveformdatablock/pushdataintodatablock.cpp
	src/yzvstcomponents/lfowaveformview/callwaveformdraw.cpp
)
add_library(yzvstcomponents::yzvstcomponents ALIAS yzvstcomponents)

target_include_directories(yzvstcomponents PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

target_link_libraries(yzvstcomponents
    PUBLIC
	yzaudiolib
        vstgui_support
)

target_compile_features(yzvstcomponents
 PUBLIC cxx_std_17)