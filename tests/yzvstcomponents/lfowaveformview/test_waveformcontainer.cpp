
#include <gtest/gtest.h>

#include <vector>

#include "yzvstcomponents/lfowaveformview/idrawwaveform.h"
#include "yzvstcomponents/lfowaveformview/iwaveformdetector.h"
#include "yzvstcomponents/lfowaveformview/waveformcontainer.h"
#include "yzvstcomponents/lfowaveformview/waveformview.h"

using namespace yzaudiolib::vstgui::lfowaveform;

class ContainerMockDrawWaveform : public IDrawWaveform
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

class ContainerMockColorLineWidth : public IGetWaveformColorLineWidth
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

class WaveformContainerTest : public ::testing::Test
{
protected:
    void TearDown() override
    {
        container.removeAll();
    }

    ContainerMockDrawWaveform draw;
    ContainerMockColorLineWidth colorAndWidth;
    WaveformDetector status;

    VSTGUI::WaveformContainer container{
        VSTGUI::CRect(0, 0, 200, 100)
    };
};

TEST_F(WaveformContainerTest, ConstructorSetsInitialSize)
{
    const auto& rect = container.getViewSize();

    EXPECT_FLOAT_EQ(rect.left, 0.0f);
    EXPECT_FLOAT_EQ(rect.top, 0.0f);
    EXPECT_FLOAT_EQ(rect.right, 200.0f);
    EXPECT_FLOAT_EQ(rect.bottom, 100.0f);

    EXPECT_EQ(container.getNbViews(), 0);
}

TEST_F(WaveformContainerTest, CreateViewAddsChildToContainer)
{
    auto* view = container.createView(
        100.0f,
        50.0f,
        draw,
        status,
        colorAndWidth
    );

    ASSERT_NE(view, nullptr);

    EXPECT_EQ(container.getNbViews(), 1);
    EXPECT_EQ(container.getView(0), view);
    EXPECT_TRUE(status.getAliveStatus());
}

TEST_F(WaveformContainerTest, CreateViewUsesRequestedSize)
{
    auto* view = container.createView(
        120.0f,
        60.0f,
        draw,
        status,
        colorAndWidth
    );

    ASSERT_NE(view, nullptr);

    const auto& rect = view->getViewSize();

    EXPECT_FLOAT_EQ(rect.left, 0.0f);
    EXPECT_FLOAT_EQ(rect.top, 0.0f);
    EXPECT_FLOAT_EQ(rect.right, 120.0f);
    EXPECT_FLOAT_EQ(rect.bottom, 60.0f);
}

TEST_F(WaveformContainerTest, CreateMultipleViews)
{
    auto* firstView = container.createView(
        100.0f,
        50.0f,
        draw,
        status,
        colorAndWidth
    );

    auto* secondView = container.createView(
        150.0f,
        75.0f,
        draw,
        status,
        colorAndWidth
    );

    ASSERT_NE(firstView, nullptr);
    ASSERT_NE(secondView, nullptr);

    EXPECT_NE(firstView, secondView);

    EXPECT_EQ(container.getNbViews(), 2);
    EXPECT_EQ(container.getView(0), firstView);
    EXPECT_EQ(container.getView(1), secondView);

    EXPECT_TRUE(status.getAliveStatus());
}

TEST_F(WaveformContainerTest, RemoveAllDestroysViewsAndResetsStatus)
{
    auto* view = container.createView(
        100.0f,
        50.0f,
        draw,
        status,
        colorAndWidth
    );

    ASSERT_NE(view, nullptr);
    ASSERT_TRUE(status.getAliveStatus());

    container.removeAll();

    EXPECT_EQ(container.getNbViews(), 0);
    EXPECT_FALSE(status.getAliveStatus());
}
