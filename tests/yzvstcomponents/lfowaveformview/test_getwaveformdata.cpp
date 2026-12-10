#include <gtest/gtest.h>
#include <array>
#include <cstddef>
#include <algorithm>

#include "yzvstcomponents/lfowaveformview/waveformdatablock/getwaveformdata.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/waveformdatablock.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/ihavewaveformdatablock.h"

using namespace yzaudiolib::vstgui::lfowaveform;

class MockHaveWaveformDataBlock : public IHaveWaveformDataBlock
{
public:
    WaveformDataBlock* block = nullptr;

    WaveformDataBlock* getWaveformDataBlock() const noexcept override
    {
        return block;
    }
};

class GetWaveformDataTest : public ::testing::Test
{
protected:
    MockHaveWaveformDataBlock provider;
    GetWaveformData waveformData{ provider };
};

TEST_F(GetWaveformDataTest, InitialDataIsZero)
{
    EXPECT_EQ(waveformData.getNumSamples(), 0);
    EXPECT_DOUBLE_EQ(waveformData.getTempo(), 0.0);
    EXPECT_DOUBLE_EQ(waveformData.getProjectTime(), 0.0);
    EXPECT_DOUBLE_EQ(waveformData.getPeriodTime(), 0.0);
    EXPECT_DOUBLE_EQ(waveformData.getPhase(), 0.0);
    EXPECT_EQ(waveformData.getSamples(), nullptr);
}

TEST_F(GetWaveformDataTest, FetchWaveformDataBlockCopiesAllFields)
{
    alignas(WaveformDataBlock)
        std::array<std::byte, sizeof(WaveformDataBlock) + 3 * sizeof(float)> buffer{};

    auto* block = reinterpret_cast<WaveformDataBlock*>(buffer.data());

    const std::array<float, 3> samples{ -1.0f, 0.0f, 1.0f };

    block->numSamples = 3;
    block->tempo = 140.0;
    block->projectTime = 2.5;
    block->periodTime = 4.0;
    block->phase = 2.0;

    std::copy(samples.begin(), samples.end(), block->samples);

    provider.block = block;

    EXPECT_EQ(waveformData.fetchWaveformDataBlock(), 0);

    EXPECT_EQ(waveformData.getNumSamples(), 3);
    EXPECT_DOUBLE_EQ(waveformData.getTempo(), 140.0);
    EXPECT_DOUBLE_EQ(waveformData.getProjectTime(), 2.5);
    EXPECT_DOUBLE_EQ(waveformData.getPeriodTime(), 4.0);
    EXPECT_DOUBLE_EQ(waveformData.getPhase(), 2.0);

    ASSERT_NE(waveformData.getSamples(), nullptr);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[0], -1.0f);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[1], 0.0f);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[2], 1.0f);
}

TEST_F(GetWaveformDataTest, FetchWithNullDataBlockReturnsSuccess)
{
    provider.block = nullptr;

    EXPECT_EQ(waveformData.fetchWaveformDataBlock(), 0);
}

TEST_F(GetWaveformDataTest, FetchWithNullDataBlockPreservesPreviousData)
{
    alignas(WaveformDataBlock)
        std::array<std::byte, sizeof(WaveformDataBlock) + 2 * sizeof(float)> buffer{};

    auto* block = reinterpret_cast<WaveformDataBlock*>(buffer.data());

    block->numSamples = 2;
    block->tempo = 140.0;
    block->projectTime = 2.5;
    block->periodTime = 4.0;
    block->phase = 2.0;

    block->samples[0] = -1.0f;
    block->samples[1] = 1.0f;

    provider.block = block;

    ASSERT_EQ(waveformData.fetchWaveformDataBlock(), 0);

    const float* previousSamples = waveformData.getSamples();

    provider.block = nullptr;

    EXPECT_EQ(waveformData.fetchWaveformDataBlock(), 0);

    EXPECT_EQ(waveformData.getNumSamples(), 2);
    EXPECT_DOUBLE_EQ(waveformData.getTempo(), 140.0);
    EXPECT_DOUBLE_EQ(waveformData.getProjectTime(), 2.5);
    EXPECT_DOUBLE_EQ(waveformData.getPeriodTime(), 4.0);
    EXPECT_DOUBLE_EQ(waveformData.getPhase(), 2.0);

    EXPECT_EQ(waveformData.getSamples(), previousSamples);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[0], -1.0f);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[1], 1.0f);
}