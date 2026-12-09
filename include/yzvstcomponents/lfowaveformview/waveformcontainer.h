//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "vstgui4/vstgui/vstgui.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	class IDrawWaveform;
	class ISetWaveformStatus;
	class IGetWaveformColorLineWidth;
}

namespace VSTGUI
{
	class WaveformView;

	class WaveformContainer : public CViewContainer
	{
		using IDrawWaveform = yzaudiolib::vstgui::lfowaveform::IDrawWaveform;
		using ISetWaveformStatus = yzaudiolib::vstgui::lfowaveform::ISetWaveformStatus;
		using IGetWaveformColorLineWidth = yzaudiolib::vstgui::lfowaveform::IGetWaveformColorLineWidth;
	public:

		explicit WaveformContainer(const CRect& size);

		WaveformView* createView(float width, float height, const IDrawWaveform& draw, ISetWaveformStatus& status, const IGetWaveformColorLineWidth& colorAndWidth);
	};

} // namespace VSTGUI