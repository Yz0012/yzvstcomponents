//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzvstcomponents/lfowaveformview/icallwaveformviewdraw.h"
#include "yzvstcomponents/lfowaveformview/idrawwaveform.h"
#include "yzvstcomponents/lfowaveformview/iwaveformdetector.h"
#include "yzvstcomponents/lfowaveformview/waveformview.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/igetwaveformdata.h"
#include "yzvstcomponents/lfowaveformview/waveformcontainer.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	CallWaveformViewDraw::CallWaveformViewDraw(int width, int height, const IDrawWaveform& draw,
		ISetWaveformStatus& sStatus, const IGetWaveformStatus& gStatus,
		IGetWaveformColorLineWidth& colorAndWidth, IFetchWaveformData& data, IFetchSample& sample)
		: width_(width)
		, height_(height)
		, waveformDraw_(draw)
		, sWaveformStatus_(sStatus)
		, gWaveformStatus_(gStatus)
		, colorAndWidth_(colorAndWidth)
		, waveformData_(data)
		, fSamples_(sample)
	{

	}

	int CallWaveformViewDraw::drawWaveformView() const noexcept
	{
		if (gWaveformStatus_.getAliveStatus())
		{
			if (waveformView_)
			{
				waveformData_.fetchWaveformDataBlock();

				fSamples_.fetchSample();

				waveformView_->drawWaveform();

				return 0;
			}
		}
		return 1;
	}

	VSTGUI::CView* CallWaveformViewDraw::verifyView(VSTGUI::CView* view, const VSTGUI::UIAttributes& attributes,
		const VSTGUI::IUIDescription* description, VSTGUI::VST3Editor* editor)
	{
		VSTGUI::WaveformContainer* waveformContainer = dynamic_cast<VSTGUI::WaveformContainer*>(view);
		if (waveformContainer != nullptr)
		{
			waveformView_ = waveformContainer->createView(width_, height_, waveformDraw_, sWaveformStatus_, colorAndWidth_);
		}
		return view;
	}
}