//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzvstcomponents/lfowaveformview/waveformdatablock/getwaveformdatawithrms.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/waveformdatablockwithrms.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/ihavewaveformdatablock.h"

#include "vstgui4/vstgui/vstgui.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	GetWaveformDataWithRms::GetWaveformDataWithRms(const IHaveWaveformDataBlock& data)
		: IFetchWaveformData(data)
	{
	}

	int GetWaveformDataWithRms::fetchWaveformDataBlock()
	{
		dataBlock = youHaveDataBlock.getWaveformDataBlock();

		if (dataBlock != nullptr)
		{
			numSamples_ = dataBlock->numSamples;
			tempo_ = dataBlock->tempo;
			projectTime_ = dataBlock->projectTime;
			periodTime_ = dataBlock->periodTime;
			phase_ = dataBlock->phase;
			samples_ = dataBlock->samples;
			rms_ = dataBlock->rms;
		}

		return 0;
	}

	uint32_t GetWaveformDataWithRms::getNumSamples() const noexcept
	{
		return numSamples_;
	}

	double GetWaveformDataWithRms::getTempo() const noexcept
	{
		return tempo_;
	}

	double GetWaveformDataWithRms::getProjectTime() const noexcept
	{
		return projectTime_;
	}

	double GetWaveformDataWithRms::getPeriodTime() const noexcept
	{
		return periodTime_;
	}

	double GetWaveformDataWithRms::getPhase() const noexcept
	{
		return phase_;
	}

	const float* GetWaveformDataWithRms::getSamples() const noexcept
	{
		return samples_;
	}

	float GetWaveformDataWithRms::getRms() const noexcept
	{
		return rms_;
	}
}