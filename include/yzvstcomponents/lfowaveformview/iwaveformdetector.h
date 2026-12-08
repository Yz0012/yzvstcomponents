//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

namespace yzaudiolib::vstgui::lfowaveform
{
	class ISetWaveformStatus
	{
	public:
		virtual int setAliveStatus(bool status) = 0;
	};

	class IGetWaveformStatus
	{
	public:
		virtual bool getAliveStatus() const noexcept = 0;
	};

	// no thread safe
	class WaveformDetector : public ISetWaveformStatus, public IGetWaveformStatus
	{
	public:

		int setAliveStatus(bool status) override;
		bool getAliveStatus() const noexcept override;

	private:
		bool waveformAliveStatus_ = false;
	};
}