#pragma once

#include <forward_list>
#include <mutex>
#include "../Threadable.h"
#include "Updatable.h"

using std::chrono_literals::operator ""us;
using std::chrono_literals::operator ""ms;

namespace cmn
{

	class Simulator : public Threadable
	{
	private:
		// Vars
		std::chrono::nanoseconds _simulationInterval;
		double _timeScale;
		std::forward_list<Updatable*> _updateList;
		std::forward_list<Updatable*> _removeList;
		std::forward_list<Updatable*> _insertList;
		std::mutex _removeLock;
		std::mutex _insertLock;
		bool _isUpdating;

		void remove();
		void insert();

	protected:
		// Methods
		void run(const std::stop_token& stopToken) override;

	public:
		// Constants
		static constexpr auto DTIME_120FPS {8310us /* == ~120 fps*/};
		static constexpr auto DTIME_60FPS {16670us /* == ~60 fps*/};

		// C'tors
		Simulator();
		explicit Simulator(const std::chrono::nanoseconds& simulationInterval);
		~Simulator() override;

		// Methods
		void updateStep(double deltaTime);
		void add(Updatable* target);
		void remove(Updatable* target);

		// Setter
		void setTimeScale(double timeScale);
		void setSimulationInterval(const std::chrono::nanoseconds& simulationInterval);
	};
}
