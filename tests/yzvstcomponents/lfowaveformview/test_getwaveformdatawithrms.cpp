#include <gtest/gtest.h>

#include <array>
#include <cstddef>

#include "yzvstcomponents/lfowaveformview/waveformdatablock/waveformdatablockwithrms.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/ihavewaveformdatablock.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/getwaveformdatawithrms.h"

using namespace yzaudiolib::vstgui::lfowaveform;

class MockHaveWaveformDataBlockWithRms : public IHaveWaveformDataBlock
{
public:
    WaveformDataBlock* block = nullptr;

    WaveformDataBlock* getWaveformDataBlock() const noexcept override
    {
        return block;
    }
};

class GetWaveformDataWithRmsTest : public ::testing::Test
{
protected:
    MockHaveWaveformDataBlockWithRms provider;
    GetWaveformDataWithRms waveformData{ provider };
};

TEST_F(GetWaveformDataWithRmsTest, InitialDataIsZero)
{
    EXPECT_EQ(waveformData.getNumSamples(), 0);
    EXPECT_DOUBLE_EQ(waveformData.getTempo(), 0.0);
    EXPECT_DOUBLE_EQ(waveformData.getProjectTime(), 0.0);
    EXPECT_DOUBLE_EQ(waveformData.getPeriodTime(), 0.0);
    EXPECT_DOUBLE_EQ(waveformData.getPhase(), 0.0);
    EXPECT_FLOAT_EQ(waveformData.getRms(), 0.0f);
    EXPECT_EQ(waveformData.getSamples(), nullptr);
}

TEST_F(GetWaveformDataWithRmsTest, FetchWaveformDataBlockCopiesAllFields)
{
    alignas(WaveformDataBlock)
        std::array<std::byte, sizeof(WaveformDataBlock) + 3 * sizeof(float)> buffer{};

    auto* block = reinterpret_cast<WaveformDataBlock*>(buffer.data());

    block->numSamples = 3;
    block->tempo = 140.0;
    block->projectTime = 2.5;
    block->periodTime = 4.0;
    block->phase = 2.0;
    block->rms = 0.75f;

    block->samples[0] = -1.0f;
    block->samples[1] = 0.0f;
    block->samples[2] = 1.0f;

    provider.block = block;

    EXPECT_EQ(waveformData.fetchWaveformDataBlock(), 0);

    EXPECT_EQ(waveformData.getNumSamples(), 3);
    EXPECT_DOUBLE_EQ(waveformData.getTempo(), 140.0);
    EXPECT_DOUBLE_EQ(waveformData.getProjectTime(), 2.5);
    EXPECT_DOUBLE_EQ(waveformData.getPeriodTime(), 4.0);
    EXPECT_DOUBLE_EQ(waveformData.getPhase(), 2.0);
    EXPECT_FLOAT_EQ(waveformData.getRms(), 0.75f);

    ASSERT_NE(waveformData.getSamples(), nullptr);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[0], -1.0f);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[1], 0.0f);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[2], 1.0f);
}

TEST_F(GetWaveformDataWithRmsTest, FetchWithNullDataBlockPreservesPreviousData)
{
    alignas(WaveformDataBlock)
        std::array<std::byte, sizeof(WaveformDataBlock) + 2 * sizeof(float)> buffer{};

    auto* block = reinterpret_cast<WaveformDataBlock*>(buffer.data());

    block->numSamples = 2;
    block->tempo = 120.0;
    block->projectTime = 3.0;
    block->periodTime = 4.0;
    block->phase = 1.0;
    block->rms = 0.5f;

    block->samples[0] = -0.5f;
    block->samples[1] = 0.5f;

    provider.block = block;

    ASSERT_EQ(waveformData.fetchWaveformDataBlock(), 0);

    const float* previousSamples = waveformData.getSamples();

    provider.block = nullptr;

    EXPECT_EQ(waveformData.fetchWaveformDataBlock(), 0);

    EXPECT_EQ(waveformData.getNumSamples(), 2);
    EXPECT_DOUBLE_EQ(waveformData.getTempo(), 120.0);
    EXPECT_DOUBLE_EQ(waveformData.getProjectTime(), 3.0);
    EXPECT_DOUBLE_EQ(waveformData.getPeriodTime(), 4.0);
    EXPECT_DOUBLE_EQ(waveformData.getPhase(), 1.0);
    EXPECT_FLOAT_EQ(waveformData.getRms(), 0.5f);

    EXPECT_EQ(waveformData.getSamples(), previousSamples);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[0], -0.5f);
    EXPECT_FLOAT_EQ(waveformData.getSamples()[1], 0.5f);
}