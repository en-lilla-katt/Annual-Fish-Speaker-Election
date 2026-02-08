#include "Scenes.h"
#include <cassert>
#include <format>
#include <iostream>
#include <raylib.h>
#include <stdexcept>
#include "Game.h"
#include "Constants.h"
#include "Application.h"

int CharacterSelectionScene::currentSelection = 0;
std::string CharacterSelectionScene::tutorialText = "fish schools assemble! let the fish speakers speak!";
std::string CharacterSelectionScene::introText = std::format("Type to start (or press [SHIFT]+[ENTER]): {}", tutorialText);
CharacterSelectionScene characterSelectionScene;
CoreGameScene coreGameScene;
Scene currentScene = MAIN_MENU;
Scene nextScene = currentScene;

Scene mainMenu()
{
	// Audio
	UpdateMusicStream(musicMainMenu);
	UpdateMusicStream(music2MainMenu);

	if (IsKeyPressed(KEY_ENTER))
		return CHARACTER_SELECTION;

	// Render
	constexpr auto centerX = screenWidth / 2;
	constexpr auto centerY = screenHeight / 2;
	constexpr int spacing = 40;
	// TODO: Logo
	// const float scale = static_cast<float>(screenHeight) / static_cast<float>(_mainMenuLogo.height) * .8f;
	// auto mainMenuLogoPos = Vector2{static_cast<float>(centerX - scale * _mainMenuLogo.width / 2 - 200),
	// static_cast<float>(centerY - scale * _mainMenuLogo.height / 2)};
	BeginDrawing();
	ClearBackground(SKYBLUE);
	// DrawTextureEx(_mainMenuLogo, mainMenuLogoPos, 0.f, scale, WHITE);
	DrawTextEx(gameFont, "Welcome to the annual fish speaker election!", Vector2(centerX - 400, centerY - 200), 40, 1, BLACK);
	DrawTextEx(gameFont, "(This is a typing game, so typing only)", Vector2(centerX - 200, centerY - 150), 20, 1, BLACK);
	DrawTextEx(gameFont, "Press [ENTER] to start the game.", Vector2(centerX, centerY), 20, 1, BLACK);
	DrawTextEx(gameFont, "Press [???] to enter settings (not implemented).", Vector2(centerX, centerY + spacing), 20, 1, BLACK);
	DrawTextEx(gameFont, "Press [ESC] to quit the game (at any time, there is no restart button).", Vector2(centerX, centerY + spacing * 2), 20, 1, BLACK);
	DrawTextEx(gameFont, "Made by Extreme Programming Crew Member Purple! | 2026-02-08 | CC BY-NC 4.0 license.", Vector2(5, 5), 20, 1, DARKGRAY);
	EndDrawing();

	return MAIN_MENU;
}

Scene debugScene()
{
	constexpr auto centerX = screenWidth / 2;
	constexpr auto centerY = screenHeight / 2;

	BeginDrawing();
	ClearBackground(SKYBLUE);
	EndDrawing();

	return DEBUG;
}

void loopContent()
{
#ifdef PLATFORM_WEB
	simulator.updateStep(GetFrameTime());
#endif
	switch (currentScene)
	{
		case MAIN_MENU:
			nextScene = mainMenu();
		break;
		case CHARACTER_SELECTION:
			nextScene = characterSelectionScene.characterSelection();
		break;
		case CORE_GAME:
			nextScene = coreGameScene.coreGameLoop();
		break;
		case PAUSE_MENU:
			break;
		case SETTINGS:
			break;
		case DEBUG:
			nextScene = debugScene();
		break;
		default:
			throw std::runtime_error("Error: Unknown scene.");
	}
	if (nextScene != currentScene)
	{
		unloadScene(currentScene);
		loadScene(nextScene);
		currentScene = nextScene;
	}
}

void loop()
{
	while (!WindowShouldClose())
		loopContent();
}

void loadScene(const Scene scene)
{
	switch (scene)
	{
		case MAIN_MENU:
			PlayMusicStream(musicMainMenu);
			PlayMusicStream(music2MainMenu);
			break;
		case CHARACTER_SELECTION:
			characterSelectionScene.load();
			break;
		case CORE_GAME:
			coreGameScene.load();
			break;
		case PAUSE_MENU:
			break;
		case SETTINGS:
			break;
		case DEBUG:
			break;
		default:
			throw std::runtime_error("Error: Unknown scene.");
	}
}

void unloadScene(const Scene scene)
{
	switch (scene)
	{
		case MAIN_MENU:
			StopMusicStream(music2MainMenu);
			break;
		case CHARACTER_SELECTION:
			characterSelectionScene.unload();
			StopMusicStream(musicMainMenu);
			break;
		case CORE_GAME:
			coreGameScene.unload();
			break;
		case PAUSE_MENU:
			break;
		case SETTINGS:
			break;
		case DEBUG:
			break;
		default:
			throw std::runtime_error("Error: Unknown scene.");
	}
}
