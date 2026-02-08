#pragma once

#include "CustomUpdater.h"

namespace cmn
{
	class SelfDestructAfterUpdate : public CustomUpdater
	{
		private:
			// Vars
			double _currentCooldown;

		public:
			// C'tors
			SelfDestructAfterUpdate(Simulator* simulator, const std::function<void(double)>& customUpdate,
								  double cooldown);

			// Methods
			void update(double deltaTime) override;
			void postUpdate() override {};
	};
}
