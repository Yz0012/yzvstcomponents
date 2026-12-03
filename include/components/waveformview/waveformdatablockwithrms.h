//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once
namespace yzaudiolib::vstgui::waveform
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
		float samples[0];
		float rms;
	};
}