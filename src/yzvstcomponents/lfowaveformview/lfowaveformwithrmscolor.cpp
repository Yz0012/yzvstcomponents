//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzvstcomponents/lfowaveformview/LfoWaveformWithRmsColor.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablockwithrms.h"

#include <cmath>

namespace yzaudiolib::vstgui::lfowaveform
{
	LfoWaveformWithRmsColor::LfoWaveformWithRmsColor(float originX, float originY, float width, float height, int numSamples)
		:originX_(originX)
		, originY_(originY)
		, width_(width)
		, height_(height)
		, numSamples_(numSamples)
	{
		drawOriginY_ = originY_;
		drawOriginX_ = originX_;
		drawHeight_ = height_;
	}

	float LfoWaveformWithRmsColor::originPointX() const noexcept
	{
		return drawOriginX_;
	}

	float LfoWaveformWithRmsColor::originPointY() const noexcept
	{
		return drawOriginY_;
	}

	float LfoWaveformWithRmsColor::drawWidth() const noexcept
	{
		return drawWidth_;
	}

	float LfoWaveformWithRmsColor::drawHeight() const noexcept
	{
		return drawHeight_;
	}

	const std::vector<Point>& LfoWaveformWithRmsColor::drawPoint() const noexcept
	{
		return drawPoint_;
	}

	int LfoWaveformWithRmsColor::setSample(const WaveformDataBlock& dataBlock)
	{
		// set all params
		sampleRate_ = dataBlock.sampleRate;
		sampleSize_ = dataBlock.sampleSize;
		numChannels_ = dataBlock.numChannels;
		numSamples_ = dataBlock.numSamples;
		tempo_ = dataBlock.tempo;
		periodTime_ = dataBlock.periodTime;
		phase_ = dataBlock.phase;
		rms_ = dataBlock.rms;

		//double hostOriginX = std::fmod(projectTime_, phase_) * (width_ / phase_) + originX_;
		//if (projectTime_ != dataBlock.projectTime)
		//{
		//	drawOriginX_ = hostOriginX;
		//}
		//else
		//{
		//	drawOriginX_ += drawWidth_;
		//	if (drawOriginX_ >= originX_ + width_) drawOriginX_ = originX_;
		//}

		projectTime_ = dataBlock.projectTime;

		if (numSamples_ <= 0) return 1;
		drawPoint_.clear();
		size_t sampleNum = numSamples_;

		double hostOriginX = std::fmod(projectTime_, phase_) * (width_ / phase_) + originX_;
		drawOriginX_ = hostOriginX;

		// calculate the width that needs to be draw
		drawWidth_ = periodTime_ / (60.0 * phase_) * width_ * tempo_;

		std::vector<Point>& write = drawPoint_;

		float scaleX = drawWidth_ / sampleNum;

		for (size_t i = 0; i < sampleNum; ++i)
		{
			float drawX = drawOriginX_ + i * scaleX;
			if (drawX < width_ + originX_)
			{
				write.push_back(Point{ drawX, ((dataBlock.samples[i] + 1.0f) * 0.5f) * height_ * 0.5f + 0.25f * height_ + drawOriginY_ });
			}
			else
			{
				overflowPoint_.push_back(Point{ drawX - width_, ((dataBlock.samples[i] + 1.0f) * 0.5f) * height_ * 0.5f + 0.25f * height_ + drawOriginY_ });
			}
		}

		if (drawOriginX_ < originX_ + drawWidth_)
		{
			if (!overflowPoint_.empty())
			{
				float overflowPointWidth = overflowPoint_.back().x - overflowPoint_.front().x;
				write.insert(write.begin(), overflowPoint_.begin(), overflowPoint_.end());
				overflowPoint_.clear();

				drawOriginX_ = originX_;
				drawWidth_ += overflowPointWidth;
			}
		}

		rmsMappedToColor();
		return 0;
	}

	int LfoWaveformWithRmsColor::setColor(VSTGUI::CColor color)
	{
		color_ = color;
		return 0;
	}

	int LfoWaveformWithRmsColor::setLineWidth(double lineWidth)
	{

		if (lineWidth <= 0) return 1;

		lineWidth_ = lineWidth;
		return 0;
	}

	VSTGUI::CColor LfoWaveformWithRmsColor::getColor() const noexcept
	{
		return color_;
	}

	double LfoWaveformWithRmsColor::getLineWidth() const noexcept
	{
		return lineWidth_;
	}

	int LfoWaveformWithRmsColor::rmsMappedToColor()
	{
		uint8_t min = 55;
		uint8_t max = 255;
		uint8_t tRms = std::clamp(static_cast<uint8_t>(rms_ * 255), min, max);
		setColor(VSTGUI::CColor{ 127, 255, 0, tRms });
		return 1;
	}
}