//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include <vector>

namespace VSTGUI
{
	struct CColor;
}

namespace yzaudiolib::vstgui::lfowaveform
{
	struct Point
	{
		float x;
		float y;
	};

	struct WaveformDataBlock;

	class IDrawWaveform
	{
	public:
		virtual float originPointX() const noexcept = 0;
		virtual float originPointY() const noexcept = 0;
		virtual float drawWidth() const noexcept = 0;
		virtual float drawHeight() const noexcept = 0;
		virtual const std::vector<Point>& drawPoint() const noexcept = 0;
	};

	class ISetDrawWaveform
	{
	public:
		virtual int setSample(const WaveformDataBlock& dataBlock) = 0;
	};

	class ISetWaveformColorLineWidth
	{
	public:
		virtual int setColor(VSTGUI::CColor color) = 0;
		virtual int setLineWidth(double lineWidth) = 0;
	};

	class IGetWaveformColorLineWidth
	{
	public:
		virtual VSTGUI::CColor getColor() const noexcept = 0;
		virtual double getLineWidth() const noexcept = 0;
	};
}