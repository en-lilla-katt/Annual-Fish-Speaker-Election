#pragma once
#include <memory>
#include <vector>
#include <string>
#include <format>

#include "raylib.h"

class FlowTextBox;

enum Scene
{
	MAIN_MENU = 0,
	CHARACTER_SELECTION,
	CORE_GAME,
	PAUSE_MENU,
	SETTINGS,
	DEBUG,
};

void loop();
void loopContent(); //!< Wrapper for the web version
void loadScene(Scene scene);
void unloadScene(Scene scene);
Scene mainMenu();

class CharacterSelectionScene
{
private:
	static std::string tutorialText;
	static std::string introText;

	FlowTextBox* _tutorialFlowTextBox{};
	bool _characterSelected{};
	Music _backgroundMusic{};

	void onCharacterCorrect();
	void onCharacterWrong();
	void onTextFinished();

public:
	static int currentSelection;

	Scene characterSelection();
	void load();
	void unload();
};

class CoreGameScene
{
private:
	static constexpr int CHARACTER_CORRECT_GAIN = 20;
	static constexpr int CHARACTER_WRONG_PENALTY = -5;
	static constexpr int playerIndex = 1;
	const std::string _title = "Annual Fish Speaker Election";

	std::vector<std::unique_ptr<FlowTextBox>> _flows;
	std::vector<int> _houseSelection;
	std::vector<int> _scores;
	std::vector<int> _finishedIndices;
	Texture2D _textureFishAssembly{};
	Texture2D _textureBackground{};
	Sound _soundCorrect{};
	Sound _soundFinished{};
	Music _backgroundMusic{};
	bool _done{};

	void loopContent();
	void render();
	void onCharacterCorrect(int selectionIndex);
	void onCharacterWrong(int selectionIndex);
	void onTextFinished(int selectionIndex);
	void update();

public:
	Scene coreGameLoop();
	void load();
	void unload();
};
