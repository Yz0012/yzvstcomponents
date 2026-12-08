//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "idrawwaveform.h"

#include "vstgui4/vstgui/vstgui.h"

namespace yzaudiolib::vstgui::lfowaveform
{
	struct WaveformDataBlock;
	class LfoWaveformWithRmsColor : public IDrawWaveform, public ISetDrawWaveform, public ISetWaveformColorLineWidth, public IGetWaveformColorLineWidth
	{
	public:
		LfoWaveformWithRmsColor(float originX, float originY, float width, float height, int numSamples);

		float originPointX() const noexcept override;
		float originPointY() const noexcept override;
		float drawWidth() const noexcept override;
		float drawHeight() const noexcept override;
		const std::vector<Point>& drawPoint() const noexcept override;

		int setSample(const WaveformDataBlock& dataBlock) override;

		int setColor(VSTGUI::CColor color) override;
		int setLineWidth(double lineWidth) override;

		VSTGUI::CColor getColor() const noexcept override;
		double getLineWidth() const noexcept override;

		virtual int rmsMappedToColor();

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
		std::vector<Point> drawPoint_;
		std::vector<Point> overflowPoint_;
		float rms_ = 0.0;

		VSTGUI::CColor color_ = VSTGUI::CColor{ static_cast<uint8_t>(114), static_cast<uint8_t>(514), static_cast<uint8_t>(191), static_cast<uint8_t>(255) };
		double lineWidth_ = 1.0;
	};
}