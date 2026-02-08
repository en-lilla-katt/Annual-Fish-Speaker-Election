#pragma once

namespace cmn
{
	template<typename TAccumulative>
	class Cooldown
	{
	private:
		TAccumulative _cooldown;
		TAccumulative _current;

	public:
		explicit Cooldown(TAccumulative cooldown);

		void fire();
		void update(TAccumulative deltaTime);
		bool ready();
		bool fireOnReady();
		bool fireOnReadyUpdate(TAccumulative deltaTime);

		const TAccumulative& getCooldown() const { return _cooldown; }
		const TAccumulative& getCurrent() const { return _current; }
	};
}
