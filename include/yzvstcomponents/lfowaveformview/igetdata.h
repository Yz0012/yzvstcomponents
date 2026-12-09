//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

namespace yzaudiolib::vstgui::lfowaveform
{
	class IGetDataFloatRms
	{
	public:
		[[nodiscard]] virtual float getRms() const noexcept = 0;
	};
}