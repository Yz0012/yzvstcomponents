//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "igetwaveformdata.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	class GetWaveformData : public IFetchwaveformData, public IGetWaveformData
	{
	public:
		GetWaveformData(const IHaveWaveformDataBlock& data);

		// IFetchwaveformData
		int fetchWaveformDataBlock() override;

		// IGetWaveformData
		double getSampleRate() const noexcept override;
		uint16_t getSampleSize() const noexcept override;
		uint16_t getNumChannels() const noexcept override;
		uint32_t getNumSamples() const noexcept override;
		double getTempo() const noexcept override;
		double getProjectTime() const noexcept override;
		double getPeriodTime() const noexcept override;
		double getPhase() const noexcept override;
		const float* getSamples() const noexcept override;
	};
}