#include "FPSCounter.h"

cmn::FPSCounter::FPSCounter() noexcept : _accumulatedDeltaTime(0.), _lastTime(0.), _fpsCounter(0), FPS(0)
{}

void cmn::FPSCounter::updateViaDelta(double deltaTime)
{
	DeltaTime = deltaTime;
	++_fpsCounter;
	_accumulatedDeltaTime += deltaTime;
	if (_accumulatedDeltaTime < 1.)
		return;
	FPS = _fpsCounter;
	_fpsCounter = 0;
	_accumulatedDeltaTime = 0.;
}

void cmn::FPSCounter::updateViaTimestamp(double currentTime)
{
	updateViaDelta(currentTime - _lastTime);
	_lastTime = currentTime;
}
