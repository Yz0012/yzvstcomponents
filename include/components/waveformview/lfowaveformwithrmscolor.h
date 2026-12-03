//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "lfowaveform.h"

#include "vstgui4/vstgui/vstgui.h"

namespace yzaudiolib::vstgui::waveform
{
	struct WaveformDataBlock;
	class LfoWaveformWithRmsColor : public LfoWaveform
	{
	public:
		LfoWaveformWithRmsColor(float originX, float originY, float width, float height, int numSamples);

		int setSample(const WaveformDataBlock& dataBlock) override;
	};
}