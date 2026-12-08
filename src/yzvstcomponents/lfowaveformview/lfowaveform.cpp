//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzvstcomponents/lfowaveformview/lfowaveform.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/waveformdatablock.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/igetwaveformdata.h"

#include <cmath>

namespace yzaudiolib::vstgui::lfowaveform
{
	LfoWaveform::LfoWaveform(float originX, float originY, float width, float height, int numSamples,const IGetWaveformData& data)
		:originX_(originX)
		, originY_(originY)
		, width_(width)
		, height_(height)
		, numSamples_(numSamples)
		, iGetWaveformData_(data)
	{
		drawOriginY_ = originY_;
		drawOriginX_ = originX_;
		drawHeight_ = height_;
	}

	float LfoWaveform::originPointX() const noexcept
	{
		return drawOriginX_;
	}

	float LfoWaveform::originPointY() const noexcept
	{
		return drawOriginY_;
	}

	float LfoWaveform::drawWidth() const noexcept
	{
		return drawWidth_;
	}

	float LfoWaveform::drawHeight() const noexcept
	{
		return drawHeight_;
	}

	const std::vector<Point>& LfoWaveform::drawPoint() const noexcept
	{
		return drawPoint_;
	}

	int LfoWaveform::fetchSample()
	{
		// set all params
		sampleRate_ = iGetWaveformData_.getSampleRate();
		sampleSize_ = iGetWaveformData_.getSampleSize();
		numChannels_ = iGetWaveformData_.getNumChannels();
		numSamples_ = iGetWaveformData_.getNumSamples();
		tempo_ = iGetWaveformData_.getTempo();
		periodTime_ = iGetWaveformData_.getPeriodTime();
		phase_ = iGetWaveformData_.getPhase();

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

		projectTime_ = iGetWaveformData_.getProjectTime();
		const float* samples = iGetWaveformData_.getSamples();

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
				write.push_back(Point{ drawX, ((samples[i] + 1.0f) * 0.5f) * height_ * 0.5f + 0.25f * height_ + drawOriginY_ });
			}
			else
			{
				overflowPoint_.push_back(Point{ drawX - width_, ((samples[i] + 1.0f) * 0.5f) * height_ * 0.5f + 0.25f * height_ + drawOriginY_ });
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
		return 0;
	}

	int LfoWaveform::fetchColor()
	{
		return 0;
	}

	int LfoWaveform::fetchLineWidth()
	{
		return 0;
	}

	VSTGUI::CColor LfoWaveform::getColor() const noexcept
	{
		return color_;
	}

	double LfoWaveform::getLineWidth() const noexcept
	{
		return lineWidth_;
	}
}