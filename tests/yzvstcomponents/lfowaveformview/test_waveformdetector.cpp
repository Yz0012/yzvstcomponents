#include <gtest/gtest.h>

#include "yzvstcomponents/lfowaveformview/iwaveformdetector.h"

namespace
{
    using namespace yzaudiolib::vstgui::lfowaveform;

    class WaveformDetectorTest : public ::testing::Test
    {
    protected:
        WaveformDetector detector;
    };

    TEST_F(WaveformDetectorTest, InitialStatusIsFalse)
    {
        EXPECT_FALSE(detector.getAliveStatus());
    }

    TEST_F(WaveformDetectorTest, SetAliveStatusTrue)
    {
        EXPECT_EQ(detector.setAliveStatus(true), 0);
        EXPECT_TRUE(detector.getAliveStatus());
    }

    TEST_F(WaveformDetectorTest, SetAliveStatusFalse)
    {
        detector.setAliveStatus(true);

        EXPECT_EQ(detector.setAliveStatus(false), 0);
        EXPECT_FALSE(detector.getAliveStatus());
    }

    TEST_F(WaveformDetectorTest, RepeatedStatusChanges)
    {
        detector.setAliveStatus(true);
        EXPECT_TRUE(detector.getAliveStatus());

        detector.setAliveStatus(false);
        EXPECT_FALSE(detector.getAliveStatus());

        detector.setAliveStatus(true);
        EXPECT_TRUE(detector.getAliveStatus());
    }
}
