#include "Updatable.h"
#include <cassert>
#include "Simulator.h"

cmn::Updatable::Updatable(cmn::Simulator* simulator) : _simulator(simulator)
{
	assert(_simulator);
	_simulator->add(this);
}

cmn::Updatable::~Updatable()
{
	assert(_simulator);
	_simulator->remove(this);
}
