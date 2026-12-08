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

	WaveformView* WaveformContainer::createView(int width, int height, IDrawWaveform& draw, ISetWaveformStatus& status, IGetWaveformColorLineWidth& colorAndWidth)
	{
		auto waveformView = new WaveformView(CRect(0, 0, width, height), draw, status, colorAndWidth);
		addView(waveformView, CRect(0, 0, width, height), true);
		return waveformView;
	}
}