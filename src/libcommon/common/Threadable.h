#pragma once

#include <memory>
#include <thread>

namespace cmn
{
	class Threadable
	{
		private:
			// Global functions
			static void trampoline(const std::stop_token& stopToken, Threadable* host);

		protected:
			// Vars
			std::unique_ptr<std::jthread> _thread;

			// Methods
			void threadSleep(const std::chrono::nanoseconds& sleepDuration);

			// Virtual methods
			virtual void run(const std::stop_token& stopToken) = 0;

		public:
			// C'tors
			Threadable() = default;
			virtual ~Threadable() = default;
			Threadable(const Threadable&) = delete;
			Threadable(Threadable&&) = delete;
			Threadable& operator=(const Threadable&) = delete;
			Threadable& operator=(Threadable&&) = delete;

			// Methods
			void start(bool detached = false);
	};
}
