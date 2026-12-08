//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include <stdint.h>

namespace yzaudiolib::vstgui::lfowaveform
{
	struct WaveformDataBlock
	{
		double sampleRate;
		uint16_t sampleSize;
		uint16_t numChannels;
		uint32_t numSamples;
		double tempo;
		double projectTime;
		double periodTime;
		double phase;
		float rms;
		float samples[0];
	};
}