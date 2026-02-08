#include "Cooldown.h"

template<typename TAccumulative>
cmn::Cooldown<TAccumulative>::Cooldown(TAccumulative cooldown) :
	_cooldown(cooldown), _current(TAccumulative(0)) {}

template<typename TAccumulative>
void cmn::Cooldown<TAccumulative>::fire()
{
	_current = 0.;
}

template<typename TAccumulative>
void cmn::Cooldown<TAccumulative>::update(TAccumulative deltaTime)
{
	_current += deltaTime;
	if (ready()) // prevent overflow
		_current = _cooldown;
}

template<typename TAccumulative>
bool cmn::Cooldown<TAccumulative>::ready()
{
	return _current >= _cooldown;
}

template<typename TAccumulative>
bool cmn::Cooldown<TAccumulative>::fireOnReady()
{
	if (ready())
	{
		fire();
		return true;
	}
	return false;
}

template<typename TAccumulative>
bool cmn::Cooldown<TAccumulative>::fireOnReadyUpdate(TAccumulative deltaTime)
{
	update(deltaTime);
	return fireOnReady();
}

template class cmn::Cooldown<float>;
template class cmn::Cooldown<double>;
