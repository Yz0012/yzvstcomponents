//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzvstcomponents/lfowaveformview/waveformcontainer.h"
#include "yzvstcomponents/lfowaveformview/waveformView.h"
#include "yzvstcomponents/lfowaveformview/iwaveformdetector.h"

namespace VSTGUI
{
	WaveformContainer::WaveformContainer(const CRect& size)
		: CViewContainer(size)
	{
	}

	WaveformView* WaveformContainer::createView(float width, float height, const IDrawWaveform& draw, ISetWaveformStatus& status, const IGetWaveformColorLineWidth& colorAndWidth)
	{
		auto waveformView = new WaveformView(CRect(0, 0, width, height), draw, status, colorAndWidth);
		addView(waveformView, CRect(0, 0, width, height), true);
		return waveformView;
	}
}