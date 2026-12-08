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
		IFetchwaveformData(const IHaveWaveformDataBlock& data)
			:youHaveDataBlock(data){ }


		virtual int fetchWaveformDataBlock() = 0;
	protected:
		const IHaveWaveformDataBlock& youHaveDataBlock;
		WaveformDataBlock* dataBlock = nullptr;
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
	protected:
		double sampleRate_ = 0.0;
		uint16_t sampleSize_ = 0;
		uint16_t numChannels_ = 0;
		uint32_t numSamples_ = 0;
		double tempo_ = 0.0;
		double projectTime_ = 0.0;
		double periodTime_ = 0.0;
		double phase_ = 0.0;
		const float* samples_ = nullptr;
	};
}