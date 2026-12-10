#include <gtest/gtest.h>

#include <vector>
#include <string>

#include "yzvstcomponents/lfowaveformview/icallwaveformviewdraw.h"
#include "yzvstcomponents/lfowaveformview/idrawwaveform.h"
#include "yzvstcomponents/lfowaveformview/iwaveformdetector.h"
#include "yzvstcomponents/lfowaveformview/waveformcontainer.h"
#include "yzvstcomponents/lfowaveformview/waveformview.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/igetwaveformdata.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/ihavewaveformdatablock.h"

using namespace yzaudiolib::vstgui::lfowaveform;

// ------------------------------------------------------------
// Mock IDrawWaveform
// ------------------------------------------------------------

class MockDrawWaveform : public IDrawWaveform
{
public:
    float originPointX() const noexcept override { return 0.0f; }
    float originPointY() const noexcept override { return 0.0f; }
    float drawWidth() const noexcept override { return 100.0f; }
    float drawHeight() const noexcept override { return 50.0f; }

    const std::vector<Point>& drawPoint() const noexcept override
    {
        return points;
    }

    std::vector<Point> points;
};

// ------------------------------------------------------------
// Mock IGetWaveformColorLineWidth
// ------------------------------------------------------------

class MockWaveformColorLineWidth : public IGetWaveformColorLineWidth
{
public:
    VSTGUI::CColor getColor() const noexcept override
    {
        return VSTGUI::CColor(255, 255, 255, 255);
    }

    double getLineWidth() const noexcept override
    {
        return 1.0;
    }
};

// ------------------------------------------------------------
// Mock IFetchSample
// ------------------------------------------------------------

class MockFetchSample : public IFetchSample
{
public:
    explicit MockFetchSample(std::vector<std::string>& calls)
        : calls(calls)
    {
    }

    int fetchSample() override
    {
        calls.push_back("sample");
        ++callCount;
        return 0;
    }

    int callCount = 0;

private:
    std::vector<std::string>& calls;
};

// ------------------------------------------------------------
// Mock IFetchWaveformData
// ------------------------------------------------------------

class MockHaveWaveformDataBlock : public IHaveWaveformDataBlock
{
public:
    WaveformDataBlock* getWaveformDataBlock() const noexcept override
    {
        return nullptr;
    }
};

class MockFetchWaveformData : public IFetchWaveformData
{
public:
    MockFetchWaveformData(
        const IHaveWaveformDataBlock& provider,
        std::vector<std::string>& calls)
        : IFetchWaveformData(provider)
        , calls(calls)
    {
    }

    int fetchWaveformDataBlock() override
    {
        calls.push_back("data");
        ++callCount;
        return 0;
    }

    int callCount = 0;

private:
    std::vector<std::string>& calls;
};

// ------------------------------------------------------------
// Test Fixture
// ------------------------------------------------------------

class CallWaveformViewDrawTest : public ::testing::Test
{
protected:
    void TearDown() override
    {
        container.removeAll();
    }

    std::vector<std::string> calls;

    MockDrawWaveform draw;
    MockWaveformColorLineWidth colorAndWidth;
    MockFetchSample sample{ calls };
    WaveformDetector status;
    MockHaveWaveformDataBlock provider;
    MockFetchWaveformData data{ provider, calls };

    VSTGUI::WaveformContainer container{
        VSTGUI::CRect(0, 0, 200, 100)
    };

    CallWaveformViewDraw waveformDraw{
        100.0f,
        50.0f,
        draw,
        colorAndWidth,
        sample,
        status,
        status,
        data
    };
};

// ------------------------------------------------------------
// Tests
// ------------------------------------------------------------

TEST_F(CallWaveformViewDrawTest, DrawReturnsErrorWhenWaveformIsNotAlive)
{
    EXPECT_FALSE(status.getAliveStatus());

    EXPECT_EQ(waveformDraw.drawWaveformView(), 1);

    EXPECT_EQ(data.callCount, 0);
    EXPECT_EQ(sample.callCount, 0);
}

TEST_F(CallWaveformViewDrawTest, DrawReturnsErrorWhenViewHasNotBeenCreated)
{
    status.setAliveStatus(true);

    EXPECT_EQ(waveformDraw.drawWaveformView(), 1);

    EXPECT_EQ(data.callCount, 0);
    EXPECT_EQ(sample.callCount, 0);
}

TEST_F(CallWaveformViewDrawTest, CreateViewWithNullContainerReturnsError)
{
    EXPECT_EQ(waveformDraw.createView(nullptr), 1);
}

TEST_F(CallWaveformViewDrawTest, CreateViewSetsWaveformAliveStatus)
{
    EXPECT_FALSE(status.getAliveStatus());

    EXPECT_EQ(waveformDraw.createView(&container), 0);

    EXPECT_TRUE(status.getAliveStatus());
}

TEST_F(CallWaveformViewDrawTest, DrawFetchesDataAndSamplesInOrder)
{
    ASSERT_EQ(waveformDraw.createView(&container), 0);

    ASSERT_TRUE(status.getAliveStatus());

    EXPECT_EQ(waveformDraw.drawWaveformView(), 0);

    EXPECT_EQ(data.callCount, 1);
    EXPECT_EQ(sample.callCount, 1);

    ASSERT_EQ(calls.size(), 2u);
    EXPECT_EQ(calls[0], "data");
    EXPECT_EQ(calls[1], "sample");
}

TEST_F(CallWaveformViewDrawTest, DrawDoesNotFetchDataWhenStatusBecomesFalse)
{
    ASSERT_EQ(waveformDraw.createView(&container), 0);

    status.setAliveStatus(false);

    EXPECT_EQ(waveformDraw.drawWaveformView(), 1);

    EXPECT_EQ(data.callCount, 0);
    EXPECT_EQ(sample.callCount, 0);
}