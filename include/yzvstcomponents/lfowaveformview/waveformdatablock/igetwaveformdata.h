//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include <stdint.h>

namespace yzaudiolib::vstgui::lfowaveform
{
	struct WaveformDataBlock;
	class IHaveWaveformDataBlock;
	class IFetchwaveformData
	{
	public:
		IFetchwaveformData(const IHaveWaveformDataBlock&);
		virtual int fetchWaveformDataBlock() = 0;
	private:
		IHaveWaveformDataBlock& youHaveDataBlock;
		WaveformDataBlock* dataBlock;
	};

	class IGetWaveformData
	{
	public:
		virtual double getSampleRate() const noexcept = 0;
		virtual uint16_t getSampleSize() const noexcept = 0;
		virtual uint16_t getNumChannels() const noexcept = 0;
		virtual uint32_t getNumSamples() const noexcept = 0;
		virtual double getTempo() const noexcept = 0;
		virtual double getProjectTime() const noexcept = 0;
		virtual double getPeriodTime() const noexcept = 0;
		virtual double getPhase() const noexcept = 0;
		virtual const float* getSamples() const noexcept = 0;
	};
}