### yzvstcomponents

i use these components in my every vst project

it depends on my project [yzaudiolib](https://github.com/Yz0012/yzaudiolib)

of course, you can also use in your project

## how i use these components?

vst project has a CMakeLists

i use `FetchContent` include to my vst project like this

```
include(FetchContent)

FetchContent_Declare(
    yzaudiolib
    GIT_REPOSITORY https://github.com/Yz0012/yzaudiolib.git
    GIT_TAG        main
)

FetchContent_Declare(
    yzvstcomponents
    GIT_REPOSITORY https://github.com/Yz0012/yzvstcomponents.git
    GIT_TAG        main
)

FetchContent_MakeAvailable(yzaudiolib)

FetchContent_MakeAvailable(yzvstcomponents)

target_link_libraries(YGain
    PRIVATE
        sdk
        yzaudiolib
        yzvstcomponents
)
```

and run `cmake -S . -B build` on the parent folder of the build folder

that's all

### run tests

in your vst project cmakelists.txt

```txt
# unit test

option(BUILD_TESTING
    "Build unit tests"
    ON
)

include(CTest)

if(BUILD_TESTING)

    include(FetchContent)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )

    FetchContent_MakeAvailable(googletest)

    // add the test cpp which you want to

    add_executable(lfowaveformview_tests
    ${yzvstcomponents_SOURCE_DIR}/tests/yzvstcomponents/lfowaveformview/test_lfowaveform.cpp
    ${yzvstcomponents_SOURCE_DIR}/tests/yzvstcomponents/lfowaveformview/test_waveformdetector.cpp
    ${yzvstcomponents_SOURCE_DIR}/tests/yzvstcomponents/lfowaveformview/test_getwaveformdata.cpp
    ${yzvstcomponents_SOURCE_DIR}/tests/yzvstcomponents/lfowaveformview/test_getwaveformdatawithrms.cpp
    ${yzvstcomponents_SOURCE_DIR}/tests/yzvstcomponents/lfowaveformview/test_callwaveformdraw.cpp
    ${yzvstcomponents_SOURCE_DIR}/tests/yzvstcomponents/lfowaveformview/test_waveformview.cpp
    ${yzvstcomponents_SOURCE_DIR}/tests/yzvstcomponents/lfowaveformview/test_waveformcontainer.cpp
    ${yzvstcomponents_SOURCE_DIR}/tests/yzvstcomponents/lfowaveformview/test_waveformcreator.cpp
    )

    target_link_libraries(lfowaveformview_tests
        PRIVATE
            yzvstcomponents
            GTest::gtest_main
    )

    target_compile_features(lfowaveformview_tests
        PRIVATE
            cxx_std_17
    )

    include(GoogleTest)

    gtest_discover_tests(lfowaveformview_tests)

endif()
```