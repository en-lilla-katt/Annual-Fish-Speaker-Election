#pragma once

namespace cmn
{
	class Simulator;

	class Updatable
	{
	private:
		// Vars
		Simulator* _simulator;

	public:
		// C'tors
		explicit Updatable(Simulator* simulator);
		virtual ~Updatable();

		// Virtual methods
		// TODO: is update then post update not the same as a priority queue?
		virtual void update(double deltaTime) = 0;
		virtual void postUpdate() = 0;
	};
}
