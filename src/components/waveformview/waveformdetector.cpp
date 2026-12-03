//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "components/waveformview/iwaveformdetector.h"

namespace yzaudiolib::vstgui::waveform
{
	int WaveformDetector::setAliveStatus(bool status)
	{
		waveformAliveStatus_ = status;
		return 0;
	}

	bool WaveformDetector::getAliveStatus() const noexcept
	{
		return waveformAliveStatus_;
	}
}