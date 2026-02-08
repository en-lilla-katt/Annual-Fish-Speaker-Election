#include "CustomUpdater.h"

cmn::CustomUpdater::CustomUpdater(cmn::Simulator* simulator, const std::function<void(double)>& customUpdate) :
		Updatable(simulator), _customUpdate(customUpdate)
{}

void cmn::CustomUpdater::update(double deltaTime)
{
	_customUpdate(deltaTime);
}
