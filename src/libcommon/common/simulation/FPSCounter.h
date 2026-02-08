#pragma once

#include <cstdlib>

namespace cmn
{
	class FPSCounter
	{
		private:
			// Vars
			double _accumulatedDeltaTime;
			double _lastTime;
			size_t _fpsCounter;

		public:
			// Vars
			size_t FPS; ///< The current frames per second. Note: First few samples are inaccurate.
			double DeltaTime; ///< The current delta between frame updates.

			// C'tors
			FPSCounter() noexcept;

			// Methods
			/**
			 * Calculates the time passed by from timestamps.
			 * Example timestamp sources:
			 * - glfwGetTime()
			 * - std::chrono::duration<double>(std::chrono::system_clock::now() - initialTime).count()
			 *
			 * @param currentTime Now.
			 */
			void updateViaTimestamp(double currentTime);
			/**
			 * Calculates the time passed by as accumulation of deltas.
			 *
			 * @param deltaTime Time passed since last update.
			 */
			void updateViaDelta(double deltaTime);
	};
}
