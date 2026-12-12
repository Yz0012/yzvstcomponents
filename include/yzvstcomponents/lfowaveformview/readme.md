## lfowaveform组件

lfowaveform是一个绘制一个设定好的周期内（比如一小节）的vstgui波形组件，它需要从宿主中获取游标位置，以算出自己在一个可以自定义的周期内的位置，随后计算一段采样绘制需要的宽，绘制对应的波形图

![lfowaveformwithrms](picture/lfowaveformwithrms.png)

## 使用方法

### 在vst的processor端需要导入头文件

```cpp
#include "yzvstcomponents/lfowaveformview/waveformdatablock/waveformdatablock.h"
```

随后根据vst里的dataexchange使用方法[官方教程](https://steinbergmedia.github.io/vst3_dev_portal/pages/Tutorials/Data+Exchange.html)，填入对应的数据

datablock的头文件不止一种，如果你想发送其它的数据，可以选择

```cpp
#include "yzvstcomponents/lfowaveformview/waveformdatablock/waveformdatablockwithrms.h"
```

但在接收端要有对应的代码处理新增的数据，因此组件新增功能后，可能也会新增对应的datablock，接收端也会有新增的代码，请留意本文夹内的头文件

### controller端接收datablock

导入与processor相同的datablock

```cpp
#include "yzvstcomponents/lfowaveformview/waveformdatablock/waveformdatablock.h"
```

controller需要继承一个接口，并实现方法返回datablock的指针

```cpp
#include "yzvstcomponents/lfowaveformview/waveformdatablock/ihavewaveformdatablock.h"
// ...
class YourController : public yzaudiolib::vstgui::lfowaveform::IHaveWaveformDataBlock ...
// ...
WaveformDataBlock* getWaveformDataBlock() const noexcept override;
// ...
protected:
WaveformDataBlock* dataBlock_ = nullptr;
```

实现方法
```cpp
WaveformDataBlock* YGainController::getWaveformDataBlock() const noexcept
{
	return dataBlock_;
}
```

### 创建lfowaveform并绘制

在controller处导入头文件，并创建对象

```cpp
#include "yzvstcomponents/lfowaveformview/waveformcreator.h"

tresult PLUGIN_API YGainController::initialize(FUnknown* context)
{
	// ...
	static VSTGUI::WaveformCreator waveformCreator{ static_cast<int>(width),static_cast<int>(height) };

	return kResultTrue;
}
```

接下来导入以下头文件

```cpp
#include "yzvstcomponents/lfowaveformview/lfowaveform.h"
#include "yzvstcomponents/lfowaveformview/iwaveformdetector.h"
#include "yzvstcomponents/lfowaveformview/waveformview.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/getwaveformdata.h"
#include "yzvstcomponents/lfowaveformview/icallwaveformviewdraw.h"
```

创建对象

```cpp
protected:
    //...
	float width = 300;
	float height = 200;
	float padding = 30;
	yzaudiolib::vstgui::lfowaveform::GetWaveformData getWaveformData{ *this };
	yzaudiolib::vstgui::lfowaveform::LfoWaveform lfoWaveform{ padding,padding,width - 2 * padding,height - 2 * padding ,32,getWaveformData };
	yzaudiolib::vstgui::lfowaveform::WaveformDetector waveformDetector;
	yzaudiolib::vstgui::lfowaveform::CallWaveformViewDraw drawWaveform{ width, height, lfoWaveform, lfoWaveform, lfoWaveform, waveformDetector, waveformDetector, getWaveformData };
```

你需要重写VST3EditorDelegate里的`verifyView`方法

```cpp
VSTGUI::CView* YGainController::verifyView(VSTGUI::CView* view, const VSTGUI::UIAttributes& attributes,
	const VSTGUI::IUIDescription* description, VSTGUI::VST3Editor* editor)
{
	VSTGUI::WaveformContainer* lfoWaveformView = dynamic_cast<VSTGUI::WaveformContainer*>(view);
	if (lfoWaveformView != nullptr)
	{
		drawWaveform.createView(lfoWaveformView);
	}
	return view;
}
```

最后在dataexchange的`onDataExchangeBlocksReceived`方法里或其它地方调用`CallWaveformViewDraw`的`drawWaveformView()`方法就能绘制

```cpp
void PLUGIN_API YGainController::onDataExchangeBlocksReceived(
	Vst::DataExchangeUserContextID userContextID, uint32 numBlocks, Vst::DataExchangeBlock* blocks,
	TBool onBackgroundThread)
{

	for (auto index = 0u; index < numBlocks; ++index)
	{
		if (blocks[index].blockID != Vst::InvalidDataExchangeBlockID)
		{
			dataBlock_ = reinterpret_cast<yzaudiolib::vstgui::lfowaveform::WaveformDataBlock*>(blocks[index].data);

			if (!dataBlock_) continue;

			drawWaveform.drawWaveformView();
		}
	}
}
```

### 更换到其它功能的lfowaveform组件

作者已经提前写好了一个新的功能，在processor端计算rms，发送到controller端，以rms作为自变量映射为不同颜色的波形作为演示

只需要进行几个简单的替换

processor和controller两端都需要把datablock的头文件替换成

```cpp
#include "yzvstcomponents/lfowaveformview/waveformdatablock/waveformdatablockwithrms.h"
```

在controller里，把lfowaveform.h改成lfowaveformwithrms.h，getwaveformdata.h改成getwaveformdatawithrms.h

```cpp
#include "yzvstcomponents/lfowaveformview/lfowaveformwithrms.h"
#include "yzvstcomponents/lfowaveformview/waveformdatablock/getwaveformdatawithrms.h"

protected:
    yzaudiolib::vstgui::lfowaveform::GetWaveformDataWithRms getWaveformData{ *this };
    yzaudiolib::vstgui::lfowaveform::LfoWaveformWithColor lfoWaveform{ padding,padding,width - 2 * padding,height - 2 * padding ,32,getWaveformData };
```

然后就完成了！无需再改任何东西

## datablock需要填的数据

```cpp
struct WaveformDataBlock
{
	uint32_t numSamples; // 采样数
	double tempo; // bpm
	double projectTime; // 宿主提供的时间
	double periodTime; // 这段采样有多长时间
	double phase; // 1表示4小节
	float rms; // 计算好的rms
	float samples[0]; // 采样
};
```