
#include <gtest/gtest.h>

#include <vector>

#include "yzvstcomponents/lfowaveformview/idrawwaveform.h"
#include "yzvstcomponents/lfowaveformview/iwaveformdetector.h"
#include "yzvstcomponents/lfowaveformview/waveformview.h"

using namespace yzaudiolib::vstgui::lfowaveform;

// ------------------------------------------------------------
// Mock IDrawWaveform
// ------------------------------------------------------------

class MockDrawWaveform : public IDrawWaveform
{
public:
    float originPointX() const noexcept override
    {
        return originX;
    }

    float originPointY() const noexcept override
    {
        return originY;
    }

    float drawWidth() const noexcept override
    {
        return width;
    }

    float drawHeight() const noexcept override
    {
        return height;
    }

    const std::vector<Point>& drawPoint() const noexcept override
    {
        return points;
    }

    float originX = 10.0f;
    float originY = 20.0f;
    float width = 100.0f;
    float height = 50.0f;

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
// Test Fixture
// ------------------------------------------------------------

class WaveformViewTest : public ::testing::Test
{
protected:
    MockDrawWaveform draw;
    MockWaveformColorLineWidth colorAndWidth;
    WaveformDetector status;
};

// ------------------------------------------------------------
// Tests
// ------------------------------------------------------------

TEST_F(WaveformViewTest, ConstructorSetsWaveformAliveStatus)
{
    EXPECT_FALSE(status.getAliveStatus());

    {
        VSTGUI::WaveformView view(
            VSTGUI::CRect(0, 0, 100, 50),
            draw,
            status,
            colorAndWidth
        );

        EXPECT_TRUE(status.getAliveStatus());
    }
}

TEST_F(WaveformViewTest, DestructorSetsWaveformNotAlive)
{
    {
        VSTGUI::WaveformView view(
            VSTGUI::CRect(0, 0, 100, 50),
            draw,
            status,
            colorAndWidth
        );

        ASSERT_TRUE(status.getAliveStatus());
    }

    EXPECT_FALSE(status.getAliveStatus());
}

TEST_F(WaveformViewTest, DrawWaveformReturnsSuccess)
{
    VSTGUI::WaveformView view(
        VSTGUI::CRect(0, 0, 100, 50),
        draw,
        status,
        colorAndWidth
    );

    EXPECT_EQ(view.drawWaveform(), 0);
}

TEST_F(WaveformViewTest, DrawWaveformReturnsSuccessWithEmptyPoints)
{
    draw.points.clear();

    VSTGUI::WaveformView view(
        VSTGUI::CRect(0, 0, 100, 50),
        draw,
        status,
        colorAndWidth
    );

    EXPECT_EQ(view.drawWaveform(), 0);
}
