//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "vstgui4/vstgui/vstgui.h"
#include "waveformdatablock.h"

namespace yzaudiolib::vstgui::waveform {
	class IDrawWaveform;
	class ISetWaveformStatus;
	class IGetWaveformColorLineWidth;
}

namespace VSTGUI
{
	class WaveformView;

	class WaveformContainer : public CViewContainer
	{
		using IDrawWaveform = yzaudiolib::vstgui::waveform::IDrawWaveform;
		using ISetWaveformStatus = yzaudiolib::vstgui::waveform::ISetWaveformStatus;
		using IGetWaveformColorLineWidth = yzaudiolib::vstgui::waveform::IGetWaveformColorLineWidth;
	public:

		explicit WaveformContainer(const CRect& size);

		WaveformView* createView(int width, int height, IDrawWaveform& draw, ISetWaveformStatus& status, IGetWaveformColorLineWidth& colorAndWidth);

	private:
	};

} // namespace VSTGUI