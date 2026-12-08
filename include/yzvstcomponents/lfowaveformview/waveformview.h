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
	class WaveformView : public CView
	{
		using IDrawWaveform = yzaudiolib::vstgui::lfowaveform::IDrawWaveform;
		using ISetWaveformStatus = yzaudiolib::vstgui::lfowaveform::ISetWaveformStatus;
		using IGetWaveformColorLineWidth = yzaudiolib::vstgui::lfowaveform::IGetWaveformColorLineWidth;
	public:

		explicit WaveformView(const CRect& size, IDrawWaveform& draw, ISetWaveformStatus& status, IGetWaveformColorLineWidth& colorAndWidth);
		~WaveformView();

		void draw(CDrawContext* context) override;

		int drawWaveform();

	private:
		IDrawWaveform& iDrawWaveform;
		ISetWaveformStatus& iSetWaveformStatus;
		IGetWaveformColorLineWidth& iGetWaveformColorLineWidth;
	};

} // namespace VSTGUI