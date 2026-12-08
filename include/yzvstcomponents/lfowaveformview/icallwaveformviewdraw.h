//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

// vst3editor
#include "vstgui/plugin-bindings/vst3editor.h"

namespace VSTGUI
{
	class WaveformView;
}

namespace yzaudiolib::vstgui::lfowaveform
{
	class IDrawWaveform;
	class ISetWaveformStatus;
	class IGetWaveformColorLineWidth;
	class IGetWaveformStatus;
	class IFetchWaveformData;
	class IFetchSample;

	class ICallWaveformViewDraw
	{
	public:
		virtual int drawWaveformView() const noexcept = 0;
	};

	class CallWaveformViewDraw : public ICallWaveformViewDraw, public VSTGUI::VST3EditorDelegate
	{
	public:
		CallWaveformViewDraw(int width, int height, const IDrawWaveform& draw,
			ISetWaveformStatus& sStatus, const IGetWaveformStatus& gStatus,
			IGetWaveformColorLineWidth& colorAndWidth, IFetchWaveformData& data, IFetchSample& sample);

		int drawWaveformView() const noexcept override;

		VSTGUI::CView* verifyView(VSTGUI::CView* view, const VSTGUI::UIAttributes& attributes,
			const VSTGUI::IUIDescription* description, VSTGUI::VST3Editor* editor) override;
	private:
		int width_;
		int height_;
		const IDrawWaveform& waveformDraw_;
		ISetWaveformStatus& sWaveformStatus_;
		const IGetWaveformStatus& gWaveformStatus_;
		const IGetWaveformColorLineWidth& colorAndWidth_;
		IFetchWaveformData& waveformData_;
		IFetchSample& fSamples_;
		VSTGUI::WaveformView* waveformView_ = nullptr;
	};
}