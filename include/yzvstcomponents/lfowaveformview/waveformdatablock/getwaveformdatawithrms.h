//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "getwaveformdata.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	class GetWaveformDataWithRms : public GetWaveformData
	{
	public:
		int fetchWaveformDataBlock() override;
	private:
		float rms_;
	};
}