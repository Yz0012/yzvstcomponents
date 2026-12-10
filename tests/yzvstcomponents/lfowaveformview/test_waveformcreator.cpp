
#include <gtest/gtest.h>

#include "yzvstcomponents/lfowaveformview/waveformcreator.h"
#include "yzvstcomponents/lfowaveformview/waveformcontainer.h"

class WaveformCreatorTest : public ::testing::Test
{
protected:
    VSTGUI::WaveformCreator creator{ 200, 100 };
};

TEST_F(WaveformCreatorTest, GetViewNameReturnsWaveformView)
{
    EXPECT_STREQ(creator.getViewName(), "WaveformView");
}

TEST_F(WaveformCreatorTest, GetBaseViewNameReturnsCView)
{
    EXPECT_STREQ(
        creator.getBaseViewName(),
        VSTGUI::UIViewCreator::kCView
    );
}

TEST_F(WaveformCreatorTest, GetDisplayNameReturnsWaveformView)
{
    EXPECT_STREQ(creator.getDisplayName(), "Waveform View");
}

TEST_F(WaveformCreatorTest, CreateReturnsWaveformContainer)
{
    VSTGUI::UIAttributes attributes;

    auto* view = creator.create(attributes, nullptr);

    ASSERT_NE(view, nullptr);

    auto* container = dynamic_cast<VSTGUI::WaveformContainer*>(view);

    ASSERT_NE(container, nullptr);

    view->forget();
}

TEST_F(WaveformCreatorTest, CreateUsesConstructorDimensions)
{
    VSTGUI::UIAttributes attributes;

    auto* view = creator.create(attributes, nullptr);

    ASSERT_NE(view, nullptr);

    const auto* container =
        dynamic_cast<VSTGUI::WaveformContainer*>(view);

    ASSERT_NE(container, nullptr);

    const auto& rect = container->getViewSize();

    EXPECT_FLOAT_EQ(rect.left, 0.0f);
    EXPECT_FLOAT_EQ(rect.top, 0.0f);
    EXPECT_FLOAT_EQ(rect.right, 200.0f);
    EXPECT_FLOAT_EQ(rect.bottom, 100.0f);

    view->forget();
}
