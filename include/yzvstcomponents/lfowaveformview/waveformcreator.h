//------------------------------------------------------------------------
// Copyright(c) 2026 Y_z00.
//------------------------------------------------------------------------

#pragma once

#include "vstgui4/vstgui/uidescription/iviewcreator.h"
#include "vstgui4/vstgui/uidescription/detail/uiviewcreatorattributes.h"
#include "vstgui4/vstgui/uidescription/uiviewfactory.h"
#include "vstgui4/vstgui/uidescription/uiattributes.h"
#include "vstgui4/vstgui/uidescription/uiviewcreator.h"

#include "WaveformContainer.h"

namespace VSTGUI {

	class WaveformCreator : public ViewCreatorAdapter
	{
	public:
		explicit WaveformCreator(int width, int height)
			: width(width), height(height)
		{
			UIViewFactory::registerViewCreator(*this);
		}

		~WaveformCreator()
		{
			UIViewFactory::unregisterViewCreator(*this);
		}

		IdStringPtr getViewName() const override
		{
			return "WaveformView";
		}

		IdStringPtr getBaseViewName() const override
		{
			return UIViewCreator::kCView;
		}

		UTF8StringPtr getDisplayName() const override
		{
			return "Waveform View";
		}

		CView* create(const UIAttributes& attributes, const IUIDescription* description) const override
		{
			return new WaveformContainer(CRect(0, 0, width, height));
		}

	private:
		int width;
		int height;
	};
}
