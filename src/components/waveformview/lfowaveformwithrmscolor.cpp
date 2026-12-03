//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "components/waveformview/lfowaveformwithrmscolor.h"
#include "components/waveformview/waveformdatablockwithrms.h"

namespace yzaudiolib::vstgui::waveform
{
	LfoWaveformWithRmsColor::LfoWaveformWithRmsColor(float originX, float originY, float width, float height, int numSamples)
		: LfoWaveform(originX, originY, width, height, numSamples)
	{

	}
}