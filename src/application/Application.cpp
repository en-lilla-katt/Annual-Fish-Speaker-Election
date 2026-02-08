#include "Application.h"
#include <iostream>
#include <raylib.h>
#include "common/simulation/CustomUpdater.h"
#include "common/simulation/Simulator.h"
#include "Constants.h"
#include "Scenes.h"
#include "Game.h"

static void engine_trace(int logLevel, const char* text, va_list args);

Camera2D camera;
cmn::Simulator simulator(cmn::Simulator::DTIME_120FPS);
std::vector<Texture2D> portraits;
std::vector<Music> speeches;
Music musicMainMenu;
Music music2MainMenu;
Font gameFont;

void setup()
{
	SetTraceLogCallback(engine_trace);
	SetConfigFlags(FLAG_MSAA_4X_HINT);
#ifndef PLATFORM_WEB
	SetTargetFPS(targetFPS);
#endif
	InitWindow(screenWidth, screenHeight, "Annual Fish Speaker Election");
	InitAudioDevice();
#ifndef PLATFORM_WEB
	simulator.start();
#endif

	for (const auto& house : houses)
	{
		portraits.emplace_back(LoadTexture(house.portraitPath));
		speeches.emplace_back(LoadMusicStream(house.speechPath));
	}
	musicMainMenu = LoadMusicStream(ASSET_PATH"/music/0_soundsforyou-rain-and-thunder-113218.mp3");
	music2MainMenu = LoadMusicStream(ASSET_PATH"/music/1_freesound_community-keyboard-typing-49404.mp3");
	std::vector<int> codepoints{8226/*UNICODE_BULLET*/};
	const auto tempFont = LoadFont(ASSET_PATH"/fonts/JetBrainsMono-Bold.ttf");
	for (size_t glyphIndex = 0; glyphIndex < tempFont.glyphCount; ++glyphIndex)
		codepoints.push_back(tempFont.glyphs[glyphIndex].value);
	gameFont = LoadFontEx(ASSET_PATH"/fonts/JetBrainsMono-Bold.ttf", FlowTextBox::fontSize, codepoints.data(), codepoints.size());
#ifndef PLATFORM_WEB
	GenTextureMipmaps(&gameFont.texture);
#endif
	SetTextureFilter(gameFont.texture, TEXTURE_FILTER_POINT);
	UnloadFont(tempFont);

	// End of setup
	DisableCursor();
	extern Scene currentScene;
	loadScene(currentScene);
}

void teardown()
{
	EnableCursor();

	for (const auto& texture : portraits)
		UnloadTexture(texture);
	for (const auto& music : speeches)
		UnloadMusicStream(music);
	UnloadMusicStream(musicMainMenu);
	UnloadMusicStream(music2MainMenu);
	UnloadFont(gameFont);

	CloseAudioDevice();
	CloseWindow();
}

static void engine_trace(int logLevel, const char* text, va_list args)
{
	std::string full_text;
	full_text.resize(256);
	std::vsnprintf(full_text.data(), full_text.size(), text, args);
	const auto logType = static_cast<TraceLogLevel>(logLevel);
	switch (logType)
	{
		case LOG_ERROR:
		case LOG_FATAL:
			throw std::runtime_error(std::format("Error: {}", full_text));
		case LOG_DEBUG:
			std::cout << std::format("DEBUG> {}\n", full_text);
		break;
		case LOG_INFO:
		break;
		case LOG_WARNING:
			std::cout << std::format("WARNING> {}\n", full_text);
		break;
		default:
			std::cout << std::format("> {}\n", full_text);
			break;
	}
}
