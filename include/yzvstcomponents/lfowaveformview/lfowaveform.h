//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include <vector>
#include <stdint.h>

#include "idrawwaveform.h"

#include "vstgui4/vstgui/vstgui.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	struct WaveformDataBlock;
	class IGetWaveformData;
	class LfoWaveform : public IDrawWaveform, public IFetchSample, public IFetchColorLineWidth, public IGetWaveformColorLineWidth
	{
	public:
		LfoWaveform(float originX, float originY, float width, float height, int numSamples, const IGetWaveformData& data);

		float originPointX() const noexcept override;
		float originPointY() const noexcept override;
		float drawWidth() const noexcept override;
		float drawHeight() const noexcept override;
		const std::vector<Point>& drawPoint() const noexcept override;

		int fetchSample() override;

		int fetchColor() override;
		int fetchLineWidth() override;

		VSTGUI::CColor getColor() const noexcept override;
		double getLineWidth() const noexcept override;

	private:
		float drawOriginX_ = 0.0;
		float drawOriginY_ = 0.0;
		float originX_ = 0.0;
		float originY_ = 0.0;
		float drawWidth_ = 0.0;
		float drawHeight_ = 0.0;
		float width_ = 0.0;
		float height_ = 0.0;
		double sampleRate_ = 0.0;
		uint16_t sampleSize_ = 0;
		uint16_t numChannels_ = 0;
		uint32_t numSamples_ = 0;
		double tempo_ = 0.0;
		double projectTime_ = 0.0;
		double periodTime_ = 0.0;
		double phase_ = 0.0;
		size_t readIndex_ = 0;
		Point lastOnePoint = Point{ 0.0,0.0 };
		std::vector<Point> drawPoint_;
		std::vector<Point> overflowPoint_;
		float overflowPointWidth = 0.0;

		const IGetWaveformData& iGetWaveformData_;

		VSTGUI::CColor color_ = VSTGUI::CColor{ static_cast<uint8_t>(114), static_cast<uint8_t>(514), static_cast<uint8_t>(191), static_cast<uint8_t>(255) };
		double lineWidth_ = 1.0;
	};
}