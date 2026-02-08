#include "SelfDestructAfterUpdate.h"

void cmn::SelfDestructAfterUpdate::update(double deltaTime)
{
	_currentCooldown -= deltaTime;
	if (_currentCooldown <= 0.f)
	{
		CustomUpdater::update(deltaTime);
		delete this; // This is ok. Simulator list gets cleaned before each use.
		// TODO: what if someone else has references on this?
		// TODO: Maybe a bit dangerous, if the object lives not on the heap, can we assert this?
	}
}

cmn::SelfDestructAfterUpdate::SelfDestructAfterUpdate(cmn::Simulator* simulator,
														 const std::function<void(double)>& customUpdate,
														 double cooldown) :
		CustomUpdater(simulator, customUpdate), _currentCooldown(cooldown)
{}
