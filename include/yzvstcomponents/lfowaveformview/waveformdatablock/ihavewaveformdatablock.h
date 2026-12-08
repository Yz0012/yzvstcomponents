//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

namespace yzaudiolib::vstgui::lfowaveform
{
	struct WaveformDataBlock;
	class IHaveWaveformDataBlock
	{
	public:
		virtual WaveformDataBlock* getWaveformDataBlock() const noexcept = 0;
	};
}