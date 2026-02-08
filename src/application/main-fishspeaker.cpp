#include <iostream>
#include <raylib.h>
#include "common/simulation/CustomUpdater.h"
#include "common/simulation/Simulator.h"
#include "Application.h"
#include "Constants.h"
#include "Scenes.h"
#include "Game.h"
#if defined(PLATFORM_WEB)
	#include <emscripten/emscripten.h>
#endif

void loopWrapper(void);

int main()
{
	std::cout << "Made by Extreme Programming Crew Member Purple! | 2026-02-08 | CC BY-NC 4.0 license." << std::endl;
	try
	{
		setup();
		TraceLog(LOG_INFO, "Setup done.");
#ifdef PLATFORM_WEB
		emscripten_set_main_loop(loop, 0, true);
#else
		loop();
#endif
		teardown();
	}
	catch (const std::exception& ex)
	{
		std::cerr << ex.what() << "\n";
		std::exit(EXIT_FAILURE);
	}

	return EXIT_SUCCESS;
}
