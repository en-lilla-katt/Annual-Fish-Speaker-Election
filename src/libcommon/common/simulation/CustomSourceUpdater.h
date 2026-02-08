#pragma once

#include <functional>
#include "Updatable.h"

namespace cmn
{
	template<class T>
	class CustomSourceUpdater : public Updatable
	{
		private:
			// Vars
			std::function<void(double, T&)> _customUpdate;
			T* _source;

		public:
			// C'tors
			CustomSourceUpdater(Simulator* simulator, const std::function<void(double, T&)>& customUpdate,
								T* source) :
					Updatable(simulator), _customUpdate(customUpdate), _source(source)
			{}

			// Methods
			void update(double deltaTime) override
			{
				_customUpdate(deltaTime, *_source);
			}

			void postUpdate() override {}
	};
}
