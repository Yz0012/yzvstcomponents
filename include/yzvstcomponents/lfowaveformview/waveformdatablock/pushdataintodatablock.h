//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzaudiolib/tools/ihavecontainer.h"

#include <stdint.h>

namespace yzaudiolib::vstgui::lfowaveform
{
	class PushDataIntoDataBlock : public IHaveContainer
	{
	public:
		uint16_t fetchData() override;
	};
}