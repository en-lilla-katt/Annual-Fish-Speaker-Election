#include "Simulator.h"

using namespace std::chrono_literals;

cmn::Simulator::Simulator() :
		_simulationInterval(0s), _timeScale(1.), _isUpdating(false)
{}

cmn::Simulator::Simulator(const std::chrono::nanoseconds& simulationInterval) :
		_simulationInterval(simulationInterval), _timeScale(1.), _isUpdating(false)
{}

cmn::Simulator::~Simulator()
{
	_thread.reset();
}

void cmn::Simulator::run(const std::stop_token& stopToken)
{
	typedef std::chrono::high_resolution_clock clock;

	while (!stopToken.stop_requested())
	{
		const clock::time_point start = clock::now();
		threadSleep(_simulationInterval);

		const auto deltaTime = std::chrono::duration<double>(clock::now() - start).count();
		updateStep(deltaTime);
	}
}

void cmn::Simulator::updateStep(double deltaTime)
{
	deltaTime *= _timeScale;
	_isUpdating = true;
	remove();
	insert();
	for (const auto& item : _updateList)
		item->update(deltaTime);
	remove();
	insert();
	for (const auto& item : _updateList)
		item->postUpdate();
	_isUpdating = false;
}

void cmn::Simulator::add(cmn::Updatable* target)
{
	std::lock_guard lock(_insertLock);
	_insertList.push_front(target);
}

void cmn::Simulator::remove(cmn::Updatable* target)
{
	{
		// remove target from insert list first
		std::lock_guard lock(_insertLock);
		if (_insertList.remove(target))
			return;
	}
	std::lock_guard lock(_removeLock);
	_removeList.push_front(target);
}

void cmn::Simulator::setTimeScale(double timeScale)
{
	_timeScale = timeScale;
}

void cmn::Simulator::setSimulationInterval(const std::chrono::nanoseconds& simulationInterval)
{
	_simulationInterval = simulationInterval;
}

void cmn::Simulator::remove()
{
	std::lock_guard lock(_removeLock);
	for (const auto& target : _removeList)
		_updateList.remove(target);
	_removeList.clear();
}

void cmn::Simulator::insert()
{
	std::lock_guard lock(_insertLock);
	for (const auto& target : _insertList)
		_updateList.push_front(target);
	_insertList.clear();
}
