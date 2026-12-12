//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "yzvstcomponents/lfowaveformview/lfowaveform.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/igetwaveformdata.h"

#include <cmath>

namespace yzaudiolib::vstgui::lfowaveform
{
	LfoWaveform::LfoWaveform(float originX, float originY, float width, float height, int numSamples, const IGetWaveformData& data)
		:originX_(originX)
		, originY_(originY)
		, width_(width)
		, height_(height)
		, numSamples_(numSamples)
		, iGetWaveformData_(data)
	{
		drawOriginX_ = originX_;
		drawHeight_ = height_ + originY_;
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
		numSamples_ = iGetWaveformData_.getNumSamples();
		tempo_ = iGetWaveformData_.getTempo();
		periodTime_ = iGetWaveformData_.getPeriodTime();
		phase_ = iGetWaveformData_.getPhase();

		if (projectTime_ != iGetWaveformData_.getProjectTime())
		{
			projectTime_ = iGetWaveformData_.getProjectTime();
			double hostOriginX = std::fmod(projectTime_, phase_) * (width_ / phase_) + originX_;
			drawOriginX_ = hostOriginX;

			const float* samples = iGetWaveformData_.getSamples();

			drawPoint_.clear();
			if (numSamples_ <= 0) return 1;
			if (phase_ <= 0) return 1;
			if (samples == nullptr) return 1;
			size_t sampleNum = numSamples_;

			// calculate the width that needs to be draw
			drawWidth_ = periodTime_ / (60.0 * phase_) * width_ * tempo_;

			float oneSampleWidth = drawWidth_ / sampleNum;
			drawWidth_ += oneSampleWidth;

			std::vector<Point>& write = drawPoint_;

			float scaleX = drawWidth_ / sampleNum;

			if (std::abs(lastOnePoint.x - drawOriginX_) <= scaleX * 1.5f)
			{
				drawPoint_.push_back(lastOnePoint);
			}

			for (size_t i = 0; i < sampleNum; ++i)
			{
				float drawX = drawOriginX_ + i * scaleX;
				if (drawX < width_ + originX_)
				{
					Point p = Point{ drawX, ((samples[i] + 1.0f) * 0.5f) * height_ * 0.5f + 0.25f * height_ + originY_ };
					write.push_back(p);
					if (i == sampleNum - 1)
					{
						lastOnePoint = p;
					}
				}
				else
				{
					Point p = Point{ drawX - width_, ((samples[i] + 1.0f) * 0.5f) * height_ * 0.5f + 0.25f * height_ + originY_ };
					overflowPoint_.push_back(p);
					if (i == sampleNum - 1)
					{
						lastOnePoint = p;
					}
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
		}
		else
		{
			drawOriginX_ += drawWidth_;
			if (drawOriginX_ >= originX_ + width_)
			{
				drawPoint_.clear();
				overflowPoint_.clear();
				drawOriginX_ = originX_;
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