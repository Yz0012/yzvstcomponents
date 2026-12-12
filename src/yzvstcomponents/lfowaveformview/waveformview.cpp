//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#include "yzvstcomponents/lfowaveformview/waveformview.h"
#include "yzvstcomponents/lfowaveformview/idrawwaveform.h"
#include "yzvstcomponents/lfowaveformview/iwaveformdetector.h"

#include <cmath>

namespace VSTGUI
{
	WaveformView::WaveformView(const CRect& size, const IDrawWaveform& draw, ISetWaveformStatus& status, const IGetWaveformColorLineWidth& colorAndWidth)
		: CView(size)
		, iDrawWaveform(draw)
		, iSetWaveformStatus(status)
		, iGetWaveformColorLineWidth(colorAndWidth)
	{
		iSetWaveformStatus.setAliveStatus(true);
	}

	WaveformView::~WaveformView()
	{
		iSetWaveformStatus.setAliveStatus(false);
	}

	void WaveformView::draw(CDrawContext* context)
	{
		CGraphicsPath* strokePath = context->createGraphicsPath();
		if (strokePath && !iDrawWaveform.drawPoint().empty())
		{
			auto numPoints = iDrawWaveform.drawPoint().size();
			strokePath->beginSubpath(iDrawWaveform.drawPoint().at(0).x, iDrawWaveform.drawPoint().at(0).y);
			for (size_t i = 1; i < numPoints; ++i)
			{
				strokePath->addLine(iDrawWaveform.drawPoint().at(i).x, iDrawWaveform.drawPoint().at(i).y);
			}

			context->setFrameColor(iGetWaveformColorLineWidth.getColor());
			context->setLineWidth(iGetWaveformColorLineWidth.getLineWidth());
			context->drawGraphicsPath(strokePath, CDrawContext::kPathStroked);
			strokePath->forget();
		}
	}

	int WaveformView::drawWaveform()
	{
		invalidRect(CRect{ iDrawWaveform.originPointX() ,iDrawWaveform.originPointY() ,iDrawWaveform.originPointX() + iDrawWaveform.drawWidth() ,iDrawWaveform.originPointY() + iDrawWaveform.drawHeight()});
		return 0;
	}
}