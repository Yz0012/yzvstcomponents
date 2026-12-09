//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzvstcomponents/lfowaveformview/lfowaveform.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/igetwaveformdata.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	class LfoWaveformWithColor : public LfoWaveform
	{
	public:
		LfoWaveformWithColor(float originX
			, float originY
			, float width
			, float height
			, int numSamples
			, const IGetWaveformDataWithRms& data);
		int fetchSample() override;
		int fetchColor() override;
		VSTGUI::CColor getColor() const noexcept override;
	private:
		const IGetWaveformDataWithRms& iGetWaveformDataWithRms;
		VSTGUI::CColor color2_ = VSTGUI::CColor{ static_cast<uint8_t>(114), static_cast<uint8_t>(514), static_cast<uint8_t>(191), static_cast<uint8_t>(255) };
	};
}