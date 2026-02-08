#include "Scenes.h"

#include <cassert>
#include <format>
#include <iostream>
#include <raylib.h>
#include <stdexcept>

#include "Game.h"
#include "Constants.h"
#include "Helper.h"
#include "Application.h"

void CharacterSelectionScene::onCharacterCorrect()
{}

void CharacterSelectionScene::onCharacterWrong()
{}

void CharacterSelectionScene::onTextFinished()
{
	_characterSelected = true;
}

Scene CharacterSelectionScene::characterSelection()
{
	// Music
	UpdateMusicStream(musicMainMenu);
	UpdateMusicStream(_backgroundMusic);

	// Render
	constexpr auto centerX = screenWidth / 2;
	constexpr auto centerY = screenHeight / 2;
	constexpr int portraitWidth = 240;
	constexpr int portraitHeight = 400;
	constexpr int cursorSpacing = portraitWidth + 40;
	constexpr int cursorStartX = 50;
	constexpr int cursorStartY = centerY - 400;
	constexpr int selectorSize = 40;

	int cursorX = cursorStartX;
	int cursorY = cursorStartY;
	const int selectionMax = houses.size() - 1;

	if (IsKeyPressed(KEY_F1) || IsKeyPressed(KEY_LEFT))
		currentSelection = std::max(0, currentSelection - 1);
	if (IsKeyPressed(KEY_F2) || IsKeyPressed(KEY_RIGHT))
		currentSelection = std::min(selectionMax, currentSelection + 1);
	if ((IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) && IsKeyPressed(KEY_ENTER))
		_characterSelected = true;

	BeginDrawing(); {
		ClearBackground(BLUE);

		DrawTextEx(gameFont, "Use [LEFT]/[RIGHT] or [F1]/[F2] to change your House.", Vector2(cursorX + 20, cursorY - 24), 20, 1, BLACK);
		int index = 0;
		for (const auto& house : houses)
		{
			DrawTextEx(gameFont, house.name, Vector2(cursorX + 20, cursorY), 40, 1, BLACK);
			DrawPlaceHolderRectangle(cursorX, cursorY + 40, portraitWidth, portraitHeight);
			DrawPortrait(cursorX, cursorY + 40, portraitWidth, portraits.at(index));
			DrawRectangle(cursorStartX + cursorSpacing * index + portraitWidth / 2 - selectorSize / 2,
				cursorStartY + portraitHeight + 60 + 20, selectorSize, selectorSize, BLACK);

			// TODO: draw school size
			// TODO: draw description

			cursorX += cursorSpacing;
			++index;
		}

		DrawRectangle(
			cursorStartX + cursorSpacing * currentSelection + portraitWidth / 2 - selectorSize / 2 + selectorSize / 4,
			cursorStartY + portraitHeight + 60 + 20 + selectorSize / 4, selectorSize / 2, selectorSize / 2, PURPLE);
		DrawTextEx(gameFont, introText.c_str(), Vector2(centerX - 400, centerY + 200), 20, 1, BLACK);
		_tutorialFlowTextBox->render(centerX - 400, centerY + 240, calcFlowBoxWidth());
	}
	EndDrawing();

	return _characterSelected ? CORE_GAME : CHARACTER_SELECTION;
}

void CharacterSelectionScene::load()
{
	constexpr auto centerX = screenWidth / 2;
	constexpr auto centerY = screenHeight / 2;
	// TODO: de-duplicate calculation with render call
	assert(!_tutorialFlowTextBox);
	_tutorialFlowTextBox = new PlayerFlowTextBox(&simulator, centerX - 400, centerY + 240, calcFlowBoxWidth(), tutorialText,
		std::bind(&CharacterSelectionScene::onCharacterCorrect, this),
		std::bind(&CharacterSelectionScene::onCharacterWrong, this),
		std::bind(&CharacterSelectionScene::onTextFinished, this));
	_backgroundMusic = LoadMusicStream(ASSET_PATH"/music/2_freesound_community-8bit-music-for-game-68698.mp3");
	PlayMusicStream(_backgroundMusic);
}

void CharacterSelectionScene::unload()
{
	delete _tutorialFlowTextBox;
	_tutorialFlowTextBox = nullptr;
	_characterSelected = false;
	UnloadMusicStream(_backgroundMusic);
}
