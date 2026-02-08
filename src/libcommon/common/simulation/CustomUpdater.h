#pragma once

#include <functional>
#include "Updatable.h"

namespace cmn
{
	class CustomUpdater : public Updatable
	{
		private:
			// Vars
			std::function<void(double)> _customUpdate;

		public:
			// C'tors
			CustomUpdater(Simulator* simulator, const std::function<void(double)>& customUpdate);
			virtual ~CustomUpdater() = default;

			// Methods
			void update(double deltaTime) override;
			void postUpdate() override { }
	};
}
