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
#if defined(PLATFORM_WEB)
	#include <emscripten/emscripten.h>
#endif

void CoreGameScene::render()
{
	constexpr auto centerX = screenWidth / 2;
	constexpr auto centerY = screenHeight / 2;
	constexpr int portraitSize = 240;
	constexpr int flowYMargin = 200;
	constexpr int flowX = centerX - 500;
	constexpr int initialFlowY = 200;
	int flowY = initialFlowY;

	BeginDrawing(); {
		// Background
		ClearBackground(BLACK);
		DrawTexturePro(_textureBackground, Rectangle(0, 0, _textureBackground.width, _textureBackground.height), Rectangle(0, 0, screenWidth, screenHeight), Vector2(0, 0), 0.f, WHITE);
		DrawTextEx(gameFont, _title.c_str(), Vector2(screenWidth / 2 - 400/* TODO: text length dependent*/, centerY - 430), 40, 1, BLACK);

		// Draw fish
		DrawTexturePro(_textureFishAssembly, Rectangle(0, 0, _textureFishAssembly.width, _textureFishAssembly.height),
			Rectangle(centerX + calcFlowBoxWidth() - flowX - 300, 0, static_cast<float>(screenHeight) / 16.f * 9.f, screenHeight), Vector2(0, 0), 0.f, WHITE);

		// Draw participant tracks
		int index = 0;
		for (const auto& flow : _flows)
		{
			flow->render(flowX, flowY, calcFlowBoxWidth());
			DrawPortrait(flowX - portraitSize + 20, flowY - portraitSize / 2 + FlowTextBox::boxHeight / 2, portraitSize, portraits.at(_houseSelection[index]));
			DrawRectangle(flowX + calcFlowBoxWidth() + 30, flowY + 10, 130, 60, SKYBLUE);
			DrawTextEx(gameFont, std::format("{}", _scores.at(index)).c_str(), Vector2(flowX + calcFlowBoxWidth() + 40, flowY + 20), 40, 1, BLACK);
			flowY += flowYMargin;
			++index;
		}

		// Draw finished sign
		if (_done)
		{
			const int first = _finishedIndices.front();
			int winnerIndex = std::distance(_scores.begin(), std::ranges::max_element(_scores));
			if (_scores.at(winnerIndex) == _scores.at(first))
				winnerIndex = first;
			DrawWinnerSign(_flows.at(winnerIndex)->getCursorX(), initialFlowY + flowYMargin * winnerIndex + 5);
		}
	}
	EndDrawing();
}

void CoreGameScene::onCharacterCorrect(const int selectionIndex)
{
	if (_done) return;
	const auto& flow = *_flows.at(selectionIndex);
	int bonus = flow.getCursorX() < flow.calcLowMarkerX() ? 1 : flow.getCursorX() < flow.calcHighMarkerX() ? 2 : 4;
	_scores.at(selectionIndex) += CHARACTER_CORRECT_GAIN * bonus;
	if (selectionIndex == playerIndex)
		PlaySound(_soundCorrect);
}

void CoreGameScene::onCharacterWrong(const int selectionIndex)
{
	if (_done) return;
	_scores.at(selectionIndex) += CHARACTER_WRONG_PENALTY;
}

void CoreGameScene::onTextFinished(const int selectionIndex)
{
	_done = true;
	_finishedIndices.push_back(selectionIndex); // Call is single threaded, no race condition.
	PlaySound(_soundFinished);
}

void CoreGameScene::update()
{
	UpdateMusicStream(_backgroundMusic);
	for (const int index : _houseSelection)
		UpdateMusicStream(speeches.at(index));
}

void CoreGameScene::loopContent()
{
	update();
	render();
}

Scene CoreGameScene::coreGameLoop()
{
#ifdef PLATFORM_WEB
	loopContent();
	return CORE_GAME;
#else
	while (!WindowShouldClose())
		loopContent();
#endif
	return MAIN_MENU;
}

void CoreGameScene::load()
{
	// reset
	_done = false;

	// load assets
	_textureFishAssembly = LoadTexture(ASSET_PATH"/pictures/fish_assembly2.png");
	_textureBackground = LoadTexture(ASSET_PATH"/pictures/background.png");
	// _soundCorrect = LoadSound(ASSET_PATH"/sounds/0_freesound_community-sci-fi-bubble-pop-89059.mp3");
	// _soundCorrect = LoadSound(ASSET_PATH"/sounds/1_u_iozlfd2w96-bubble-pop-283674.mp3");
	// _soundCorrect = LoadSound(ASSET_PATH"/sounds/2_edited_universfield-bubble-pop-06-351337.mp3");
	_soundCorrect = LoadSound(ASSET_PATH"/sounds/2_edited_universfield-bubble-pop-06-351337.wav");
	_soundFinished = LoadSound(ASSET_PATH"/sounds/3_xmersounds-soft-treble-win-fade-out-ending-sound-effect-416829.mp3");
	_backgroundMusic = LoadMusicStream(ASSET_PATH"/music/3_freesound_community-chiptune-loop-76520.mp3");
	PlayMusicStream(_backgroundMusic);

	// init participants
	const int housePlayer = CharacterSelectionScene::currentSelection;
	_houseSelection = {
		housePlayer,
	};
	_houseSelection.push_back(chooseNPC(_houseSelection));
	_houseSelection.push_back(chooseNPC(_houseSelection));
	std::swap(_houseSelection[0], _houseSelection[1]); // fix player position to middle
	_scores.resize(_houseSelection.size(), 0);
	for (const int index : _houseSelection)
	{
		auto& speech = speeches.at(index);
		SetMusicVolume(speech, .1f);
		SetMusicPitch(speech, 1.f);
		PlayMusicStream(speech);
	}

	// init flowboxes
	constexpr auto centerX = screenWidth / 2;
	constexpr auto centerY = screenHeight / 2;
	constexpr int flowMargin = 200;
	constexpr int flowX = centerX - 500;
	int flowY = 200;

	// NPC
	assert(_houseSelection.size() - 1 >= 0);
	_flows.emplace_back(std::make_unique<NPCFlowTextBox>(&simulator, flowX, flowY, calcFlowBoxWidth(), generateText(_houseSelection.at(0)),
		std::bind(&CoreGameScene::onCharacterCorrect, this, 0),
		std::bind(&CoreGameScene::onCharacterWrong, this, 0),
		std::bind(&CoreGameScene::onTextFinished, this, 0)));

	// player
	flowY += flowMargin;
	_flows.emplace_back(std::make_unique<PlayerFlowTextBox>(&simulator, flowX, flowY, calcFlowBoxWidth(),
		generateText(housePlayer),
		std::bind(&CoreGameScene::onCharacterCorrect, this, 1),
		std::bind(&CoreGameScene::onCharacterWrong, this, 1),
		std::bind(&CoreGameScene::onTextFinished, this, 1)));

	// NPC
	assert(_houseSelection.size() - 2 >= 0);
	flowY += flowMargin;
	_flows.emplace_back(std::make_unique<NPCFlowTextBox>(&simulator, flowX, flowY, calcFlowBoxWidth(), generateText(_houseSelection.at(2)),
		std::bind(&CoreGameScene::onCharacterCorrect, this, 2),
		std::bind(&CoreGameScene::onCharacterWrong, this, 2),
		std::bind(&CoreGameScene::onTextFinished, this, 2)));
}

void CoreGameScene::unload()
{
	_flows.resize(0);
	_houseSelection.resize(0);
	_scores.resize(0);

	// unload assets
	UnloadTexture(_textureFishAssembly);
	UnloadTexture(_textureBackground);
	UnloadSound(_soundCorrect);
	UnloadSound(_soundFinished);
	UnloadMusicStream(_backgroundMusic);
}
