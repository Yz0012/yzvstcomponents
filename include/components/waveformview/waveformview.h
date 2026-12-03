//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "vstgui4/vstgui/vstgui.h"

#include <memory>

namespace yzaudiolib::vstgui::waveform
{
	class IDrawWaveform;
	class ISetWaveformStatus;
}

namespace VSTGUI
{
	class WaveformView : public CView
	{
		using IDrawWaveform = yzaudiolib::vstgui::waveform::IDrawWaveform;
		using ISetWaveformStatus = yzaudiolib::vstgui::waveform::ISetWaveformStatus;
	public:

		explicit WaveformView(const CRect& size, IDrawWaveform& draw, ISetWaveformStatus& status);
		~WaveformView();

		void draw(CDrawContext* context) override;

		int drawWaveform();

	private:
		IDrawWaveform& iDrawWaveform;
		ISetWaveformStatus& iSetWaveformStatus;
	};

} // namespace VSTGUI