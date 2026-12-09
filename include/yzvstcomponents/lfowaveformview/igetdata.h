//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

namespace yzaudiolib::vstgui::lfowaveform
{
	namespace rms
	{
		class IGetWaveformDataWithRms;
		// float rms
		class IGetDataFloatRms
		{
		public:
			virtual float getRms() const noexcept = 0;
		};

		class IFetchDataFloatRms
		{
		public:
			[[nodiscard]] virtual int fetchRms() = 0;
		};

		class DataFloatRms : public IGetDataFloatRms, public IFetchDataFloatRms
		{
		public:
			DataFloatRms(const IGetWaveformDataWithRms& rms);
			float getRms() const noexcept override;
			int fetchRms() override;
		private:
			float rms_ = 0.0;
		};
	}
}