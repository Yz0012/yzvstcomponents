
#include <gtest/gtest.h>

#include <array>
#include <cmath>

#include "yzvstcomponents/lfowaveformview/waveformdatablock/igetwaveformdata.h"
#include "yzvstcomponents/lfowaveformview/lfowaveform.h"
#include "yzvstcomponents/lfowaveformview/lfowaveformwithcolor.h"

namespace
{
    using namespace yzaudiolib::vstgui::lfowaveform;

    class MockWaveformData : public IGetWaveformData
    {
    public:
        uint32_t numSamples = 0;
        double tempo = 120.0;
        double projectTime = 0.0;
        double periodTime = 1.0;
        double phase = 4.0;
        const float* samples = nullptr;

        uint32_t getNumSamples() const noexcept override
        {
            return numSamples;
        }

        double getTempo() const noexcept override
        {
            return tempo;
        }

        double getProjectTime() const noexcept override
        {
            return projectTime;
        }

        double getPeriodTime() const noexcept override
        {
            return periodTime;
        }

        double getPhase() const noexcept override
        {
            return phase;
        }

        const float* getSamples() const noexcept override
        {
            return samples;
        }
    };

    constexpr float EPSILON = 0.001f;

    class LfoWaveformTest : public ::testing::Test
    {
    protected:
        MockWaveformData data;

        LfoWaveform waveform{
            10.0f,
            20.0f,
            100.0f,
            40.0f,
            128,
            data
        };
    };


    // =========================================================
    // Basic tests
    // =========================================================

    TEST_F(LfoWaveformTest, InitialGeometryIsCorrect)
    {
        EXPECT_FLOAT_EQ(waveform.originPointX(), 10.0f);
        EXPECT_FLOAT_EQ(waveform.originPointY(), 0.0f);
        EXPECT_FLOAT_EQ(waveform.drawHeight(), 60.0f);
        EXPECT_FLOAT_EQ(waveform.drawWidth(), 0.0f);
        EXPECT_TRUE(waveform.drawPoint().empty());
    }


    TEST_F(LfoWaveformTest, FetchSampleWithThreeSamples)
    {
        std::array<float, 3> samples{
            -1.0f,
             0.0f,
             1.0f
        };

        data.numSamples = samples.size();
        data.samples = samples.data();

        EXPECT_EQ(waveform.fetchSample(), 0);

        const auto& points = waveform.drawPoint();

        ASSERT_EQ(points.size(), 0);

        data.projectTime = 1.0f;

        EXPECT_EQ(waveform.fetchSample(), 0);

        ASSERT_EQ(points.size(), 3);

        EXPECT_NEAR(points[0].x, 35.0f, EPSILON);
        EXPECT_NEAR(points[1].x, 57.2222f, EPSILON);
        EXPECT_NEAR(points[2].x, 79.4444f, EPSILON);

        EXPECT_NEAR(points[0].y, 30.0f, EPSILON);
        EXPECT_NEAR(points[1].y, 40.0f, EPSILON);
        EXPECT_NEAR(points[2].y, 50.0f, EPSILON);
    }


    TEST_F(LfoWaveformTest, DrawWidthDependsOnTempo)
    {
        std::array<float, 2> samples{ 0.0f, 0.5f };

        data.numSamples = samples.size();
        data.samples = samples.data();
        data.projectTime = 1.0f;

        data.tempo = 120.0;
        ASSERT_EQ(waveform.fetchSample(), 0);

        EXPECT_NEAR(waveform.drawWidth(), 75.0f, EPSILON);

        data.projectTime = 2.0f;

        data.tempo = 60.0;
        ASSERT_EQ(waveform.fetchSample(), 0);

        EXPECT_NEAR(waveform.drawWidth(), 37.5f, EPSILON);
    }


    TEST_F(LfoWaveformTest, DrawWidthDependsOnPeriodTime)
    {
        std::array<float, 2> samples{ 0.0f, 0.5f };

        data.numSamples = samples.size();
        data.samples = samples.data();
        data.projectTime = 1.0f;

        data.periodTime = 1.0;
        ASSERT_EQ(waveform.fetchSample(), 0);

        EXPECT_NEAR(waveform.drawWidth(), 75.0f, EPSILON);

        data.periodTime = 2.0;
        ASSERT_EQ(waveform.fetchSample(), 0);

        EXPECT_NEAR(waveform.drawWidth(), 75.0f, EPSILON);
    }


    TEST_F(LfoWaveformTest, ProjectTimeChangesOriginX)
    {
        std::array<float, 2> samples{ 0.0f, 0.5f };

        data.numSamples = samples.size();
        data.samples = samples.data();

        data.projectTime = 0.0;
        ASSERT_EQ(waveform.fetchSample(), 0);

        EXPECT_NEAR(waveform.originPointX(), 10.0f, EPSILON);

        data.projectTime = 1.0;
        ASSERT_EQ(waveform.fetchSample(), 0);

        EXPECT_NEAR(waveform.originPointX(), 35.0f, EPSILON);
    }


    TEST_F(LfoWaveformTest, SampleCountComesFromDataProvider)
    {
        std::array<float, 4> samples{
            -1.0f, -0.5f, 0.5f, 1.0f
        };

        data.numSamples = samples.size();
        data.samples = samples.data();
        data.projectTime = 1.0f;

        ASSERT_EQ(waveform.fetchSample(), 0);

        EXPECT_EQ(waveform.drawPoint().size(), 4);
    }


    TEST_F(LfoWaveformTest, EmptySamplesReturnError)
    {
        data.numSamples = 0;
        data.projectTime = 1.0f;
        data.samples = nullptr;

        EXPECT_EQ(waveform.fetchSample(), 1);
    }


    TEST_F(LfoWaveformTest, FetchColorReturnsSuccess)
    {
        EXPECT_EQ(waveform.fetchColor(), 0);
    }


    TEST_F(LfoWaveformTest, FetchLineWidthReturnsSuccess)
    {
        EXPECT_EQ(waveform.fetchLineWidth(), 0);
    }


    TEST_F(LfoWaveformTest, DefaultLineWidthIsOne)
    {
        EXPECT_DOUBLE_EQ(waveform.getLineWidth(), 1.0);
    }


    // boundary tests

    TEST_F(LfoWaveformTest, ProjectTimeAtPhaseBoundaryWrapsToOrigin)
    {
        std::array<float, 2> samples{ 0.0f, 0.5f };

        data.numSamples = samples.size();
        data.samples = samples.data();
        data.phase = 4.0;
        data.projectTime = 4.0;

        ASSERT_EQ(waveform.fetchSample(), 0);

        EXPECT_NEAR(waveform.originPointX(), 10.0f, EPSILON);
    }

    TEST_F(LfoWaveformTest, ProjectTimeBeyondOnePhaseWrapsCorrectly)
    {
        std::array<float, 2> samples{ 0.0f, 0.5f };

        data.numSamples = samples.size();
        data.samples = samples.data();
        data.phase = 4.0;
        data.projectTime = 9.0;

        ASSERT_EQ(waveform.fetchSample(), 0);

        // fmod(9, 4) = 1
        // 1 * (100 / 4) + 10 = 35
        EXPECT_NEAR(waveform.originPointX(), 35.0f, EPSILON);
    }

    TEST_F(LfoWaveformTest, EmptySamplesClearPreviousDrawPoints)
    {
        std::array<float, 3> samples{
            -1.0f, 0.0f, 1.0f
        };

        data.numSamples = samples.size();
        data.samples = samples.data();
        data.projectTime = 1.0f;

        ASSERT_EQ(waveform.fetchSample(), 0);
        ASSERT_EQ(waveform.drawPoint().size(), 3);


        data.numSamples = 0;
        data.projectTime = 2.0f;
        data.samples = nullptr;

        EXPECT_EQ(waveform.fetchSample(), 1);

        EXPECT_TRUE(waveform.drawPoint().empty());
    }

    TEST_F(LfoWaveformTest, ZeroPhaseReturnsError)
    {
        std::array<float, 2> samples{ 0.0f, 0.5f };

        data.numSamples = samples.size();
        data.samples = samples.data();
        data.projectTime = 1.0f;
        data.phase = 0.0;

        EXPECT_EQ(waveform.fetchSample(), 1);
        EXPECT_TRUE(waveform.drawPoint().empty());
    }

    TEST_F(LfoWaveformTest, SampleValuesOutsideNormalizedRangeAreMappedLinearly)
    {
        std::array<float, 2> samples{ -2.0f, 2.0f };

        data.numSamples = samples.size();
        data.samples = samples.data();
        data.projectTime = 1.0f;

        ASSERT_EQ(waveform.fetchSample(), 0);

        const auto& points = waveform.drawPoint();

        ASSERT_EQ(points.size(), 3);

        EXPECT_NEAR(points[0].y, 0.0f, EPSILON);
        EXPECT_NEAR(points[1].y, 20.0f, EPSILON);
    }

    class MockWaveformDataWithRms : public IGetWaveformDataWithRms
    {
    public:
        uint32_t numSamples = 0;
        double tempo = 120.0;
        double projectTime = 0.0;
        double periodTime = 1.0;
        double phase = 4.0;
        const float* samples = nullptr;
        float rms = 0.0f;

        uint32_t getNumSamples() const noexcept override
        {
            return numSamples;
        }

        double getTempo() const noexcept override
        {
            return tempo;
        }

        double getProjectTime() const noexcept override
        {
            return projectTime;
        }

        double getPeriodTime() const noexcept override
        {
            return periodTime;
        }

        double getPhase() const noexcept override
        {
            return phase;
        }

        const float* getSamples() const noexcept override
        {
            return samples;
        }

        float getRms() const noexcept override
        {
            return rms;
        }
    };

    class LfoWaveformWithColorTest : public ::testing::Test
    {
    protected:
        MockWaveformDataWithRms data;

        LfoWaveformWithColor waveform{
            10.0f,
            20.0f,
            100.0f,
            40.0f,
            128,
            data
        };
    };

    TEST_F(LfoWaveformWithColorTest, FetchColorWithZeroRmsReturnsSuccess)
    {
        data.rms = 0.0f;

        EXPECT_EQ(waveform.fetchColor(), 0);
        EXPECT_EQ(waveform.getColor().alpha, 55);
    }

    TEST_F(LfoWaveformWithColorTest, FetchColorWithHalfRmsCalculatesAlpha)
    {
        data.rms = 0.5f;

        EXPECT_EQ(waveform.fetchColor(), 0);
        EXPECT_EQ(waveform.getColor().alpha, 127);
    }

    TEST_F(LfoWaveformWithColorTest, FetchColorWithMaximumRmsUsesMaximumAlpha)
    {
        data.rms = 1.0f;

        EXPECT_EQ(waveform.fetchColor(), 0);
        EXPECT_EQ(waveform.getColor().alpha, 255);
    }

    TEST_F(LfoWaveformWithColorTest, FetchColorWithRmsAboveOneClampsAlpha)
    {
        data.rms = 2.0f;

        EXPECT_EQ(waveform.fetchColor(), 0);
        EXPECT_EQ(waveform.getColor().alpha, 255);
    }

    TEST_F(LfoWaveformWithColorTest, NegativeRmsReturnsError)
    {
        data.rms = -0.1f;

        EXPECT_EQ(waveform.fetchColor(), 1);
    }

    TEST_F(LfoWaveformWithColorTest, FetchSampleWithValidDataReturnsSuccess)
    {
        std::array<float, 3> samples{
            -1.0f, 0.0f, 1.0f
        };

        data.rms = 0.5f;
        data.numSamples = samples.size();
        data.samples = samples.data();
        data.projectTime = 1.0f;

        EXPECT_EQ(waveform.fetchSample(), 0);
        EXPECT_EQ(waveform.drawPoint().size(), 3);
    }

    TEST_F(LfoWaveformWithColorTest, FetchSampleWithNegativeRmsReturnsError)
    {
        std::array<float, 3> samples{
            -1.0f, 0.0f, 1.0f
        };

        data.rms = -0.1f;
        data.numSamples = samples.size();
        data.samples = samples.data();

        EXPECT_EQ(waveform.fetchSample(), 1);
        EXPECT_TRUE(waveform.drawPoint().empty());
    }

    TEST_F(LfoWaveformWithColorTest, FetchSampleReturnsErrorWhenBaseFetchFails)
    {
        data.rms = 0.5f;
        data.numSamples = 0;
        data.samples = nullptr;
        data.projectTime = 1.0f;

        EXPECT_EQ(waveform.fetchSample(), 1);
    }

    TEST_F(LfoWaveformWithColorTest, FetchColorUsesExpectedRgbValues)
    {
        data.rms = 0.5f;

        EXPECT_EQ(waveform.fetchColor(), 0);

        const auto color = waveform.getColor();

        EXPECT_EQ(color.red, 127);
        EXPECT_EQ(color.green, 255);
        EXPECT_EQ(color.blue, 0);
    }

    TEST_F(LfoWaveformWithColorTest, FetchColorTruncatesAlphaValue)
    {
        data.rms = 0.25f;

        EXPECT_EQ(waveform.fetchColor(), 0);

        const auto color = waveform.getColor();

        EXPECT_EQ(color.alpha, 63);
    }

    TEST_F(LfoWaveformWithColorTest, NegativeRmsPreservesPreviousColor)
    {
        data.rms = 0.5f;
        ASSERT_EQ(waveform.fetchColor(), 0);

        const auto previousColor = waveform.getColor();

        data.rms = -0.1f;
        EXPECT_EQ(waveform.fetchColor(), 1);

        const auto currentColor = waveform.getColor();

        EXPECT_EQ(currentColor.red, previousColor.red);
        EXPECT_EQ(currentColor.green, previousColor.green);
        EXPECT_EQ(currentColor.blue, previousColor.blue);
        EXPECT_EQ(currentColor.alpha, previousColor.alpha);
    }
}