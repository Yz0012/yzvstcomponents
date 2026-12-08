//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzvstcomponents/lfowaveformview/waveformdatablock/getwaveformdata.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/waveformdatablock.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/ihavewaveformdatablock.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	GetWaveformData::GetWaveformData(const IHaveWaveformDataBlock& data)
		: IFetchwaveformData(data)
	{
	}

	int GetWaveformData::fetchWaveformDataBlock()
	{
		dataBlock = youHaveDataBlock.getWaveformDataBlock();

		if (dataBlock != nullptr)
		{
			sampleRate_ = dataBlock->sampleRate;
			sampleSize_ = dataBlock->sampleSize;
			numChannels_ = dataBlock->numChannels;
			numSamples_ = dataBlock->numSamples;
			tempo_ = dataBlock->tempo;
			projectTime_ = dataBlock->projectTime;
			periodTime_ = dataBlock->periodTime;
			phase_ = dataBlock->phase;
			samples_ = dataBlock->samples;
		}

		return 0;
	}

	double GetWaveformData::getSampleRate() const noexcept
	{
		return sampleRate_;
	}

	uint16_t GetWaveformData::getSampleSize() const noexcept
	{
		return sampleSize_;
	}

	uint16_t GetWaveformData::getNumChannels() const noexcept
	{
		return numChannels_;
	}

	uint32_t GetWaveformData::getNumSamples() const noexcept
	{
		return numSamples_;
	}

	double GetWaveformData::getTempo() const noexcept
	{
		return tempo_;
	}

	double GetWaveformData::getProjectTime() const noexcept
	{
		return projectTime_;
	}

	double GetWaveformData::getPeriodTime() const noexcept
	{
		return periodTime_;
	}

	double GetWaveformData::getPhase() const noexcept
	{
		return phase_;
	}

	const float* GetWaveformData::getSamples() const noexcept
	{
		return samples_;
	}
}