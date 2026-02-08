#include "Threadable.h"

void cmn::Threadable::trampoline(const std::stop_token& stopToken, cmn::Threadable* host)
{
	host->run(stopToken);
}

void cmn::Threadable::start(bool detached)
{
	_thread = std::make_unique<std::jthread>(trampoline, this);
	if (detached)
		_thread->detach();
}

void cmn::Threadable::threadSleep(const std::chrono::nanoseconds& sleepDuration)
{
	// NOTE: look here for more accurate clock impl https://stackoverflow.com/questions/13397571/precise-thread-sleep-needed-max-1ms-error
	std::this_thread::sleep_for(sleepDuration);
}
