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
	CallWaveformViewDraw::CallWaveformViewDraw(float width, float height
		, const IDrawWaveform& draw
		, IGetWaveformColorLineWidth& colorAndWidth
		, IFetchSample& sample
		, ISetWaveformStatus& sStatus
		, const IGetWaveformStatus& gStatus
		, IFetchWaveformData& data)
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

	int CallWaveformViewDraw::createView(VSTGUI::WaveformContainer* view)
	{
		waveformContainer_ = view;
		if (waveformContainer_ != nullptr)
		{
			waveformView_ = waveformContainer_->createView(width_, height_, waveformDraw_, sWaveformStatus_, colorAndWidth_);
			return 0;
		}
		return 1;
	}
}