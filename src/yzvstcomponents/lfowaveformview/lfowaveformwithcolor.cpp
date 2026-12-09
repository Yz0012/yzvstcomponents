//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzvstcomponents/lfowaveformview/lfowaveformwithcolor.h"
#include "yzvstcomponents/lfowaveformview/igetdata.h"

#include <algorithm>

namespace yzaudiolib::vstgui::lfowaveform
{
	LfoWaveformWithColor::LfoWaveformWithColor(float originX
		, float originY
		, float width
		, float height
		, int numSamples
		, const IGetWaveformDataWithRms& data)
		: LfoWaveform(originX, originY, width, height, numSamples, data)
		, iGetWaveformDataWithRms(data)
	{

	}

	int LfoWaveformWithColor::fetchSample()
	{
		if (fetchColor() == 0)
		{
			LfoWaveform::fetchSample();
			return 0;
		}
		return 1;
	}

	int LfoWaveformWithColor::fetchColor()
	{
		float rms = iGetWaveformDataWithRms.getRms();
		if (rms >= 0)
		{
			uint8_t r = 127;
			uint8_t g = 255;
			uint8_t b = 0;
			uint8_t alpha = std::clamp(static_cast<int>(rms * 255), 55, 255);
			color2_ = VSTGUI::CColor{ r,g,b,alpha };
			return 0;
		}
		return 1;
	}

	VSTGUI::CColor LfoWaveformWithColor::getColor() const noexcept
	{
		return color2_;
	}
}