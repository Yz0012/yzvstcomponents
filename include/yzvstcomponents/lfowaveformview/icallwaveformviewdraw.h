//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

namespace VSTGUI
{
	class WaveformView;
	class WaveformContainer;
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

	class CallWaveformViewDraw : public ICallWaveformViewDraw
	{
	public:
		CallWaveformViewDraw(float width, float height
			, const IDrawWaveform& draw
			, IGetWaveformColorLineWidth& colorAndWidth
			, IFetchSample& sample
			, ISetWaveformStatus& sStatus
			, const IGetWaveformStatus& gStatus
			, IFetchWaveformData& data);

		int drawWaveformView() const noexcept override;

		int createView(VSTGUI::WaveformContainer* view);
	private:
		float width_;
		float height_;
		const IDrawWaveform& waveformDraw_;
		ISetWaveformStatus& sWaveformStatus_;
		const IGetWaveformStatus& gWaveformStatus_;
		const IGetWaveformColorLineWidth& colorAndWidth_;
		IFetchWaveformData& waveformData_;
		IFetchSample& fSamples_;
		VSTGUI::WaveformView* waveformView_ = nullptr;
		VSTGUI::WaveformContainer* waveformContainer_ = nullptr;
	};
}