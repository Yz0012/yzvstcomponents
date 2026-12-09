//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "igetwaveformdata.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	class GetWaveformDataWithRms : public IFetchWaveformData, public IGetWaveformDataWithRms
	{
	public:
		GetWaveformDataWithRms(const IHaveWaveformDataBlock& data);

		// IFetchwaveformData
		int fetchWaveformDataBlock() override;

		// IGetWaveformData
		uint32_t getNumSamples() const noexcept override;
		double getTempo() const noexcept override;
		double getProjectTime() const noexcept override;
		double getPeriodTime() const noexcept override;
		double getPhase() const noexcept override;
		const float* getSamples() const noexcept override;
		float getRms() const noexcept override;
	};
}