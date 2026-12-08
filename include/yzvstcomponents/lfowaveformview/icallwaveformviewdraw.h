//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

namespace yzaudiolib::vstgui::lfowaveform
{
	class WaveformView;

	class ICallWaveformViewDraw
	{
	public:
		virtual int drawWaveformView() const noexcept = 0;
	};

	class CallWaveformViewDraw : ICallWaveformViewDraw
	{
	public:
		int drawWaveformView() const noexcept override;
	};
}