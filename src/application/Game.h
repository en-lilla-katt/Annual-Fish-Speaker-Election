#pragma once

#include <utility>
#include <vector>
#include <cstdint>
#include <string>
#include <functional>
#include <iostream>
#include <queue>
#include <mutex>
#include <random>

#include "raylib.h"
#include "common/simulation/Cooldown.h"
#include "common/simulation/Updatable.h"

struct House
{
	int64_t schoolSize;
	const char* name;
	const char* description;
	const char* portraitPath;
	const char* speechPath;
};
enum HouseIndex
{
	Gruffwindor = 0,
	Sharkion,
	JellyFISHOVERLORDS,
	TheDonaldFishClub,
};
extern const std::vector<House> houses;

std::string generateText(int houseIndex);

class FlowTextBox : public cmn::Updatable
{
protected:
	static constexpr Color colorCorrect = GREEN;
	static constexpr Color colorWrong = RED;
	static constexpr Color colorFinished = PURPLE;
	static constexpr Color lowMarkerColor = LIGHTGRAY;
	static constexpr Color highMarkerColor = GOLD;
	static constexpr int margin = 10;
	static constexpr int markerWidth = 30;
	static constexpr int markerHeight = 20;
	const float _charCorrectCursorBonus = 40.f;
	const double _cursorSpeed = 260. / 3. * 2.;
	int _posX;
	int _posY;
	int _width;
	std::string _text;
	float _cursorX;
	uint32_t _characterCursor;
	std::function<void()> _onCharacterCorrect;
	std::function<void()> _onCharacterWrong;
	std::function<void()> _onTextFinished;
	Color _cursorColor;
	bool _done;
	float _pixelsPerChar;

	std::string createCurrentText() const;
	void processCharacter(int charIn);
	float calcMinX() const;
	float calcMaxX() const;

public:
	static constexpr int boxHeight = 80;
	static constexpr int fontSize = 40;

	FlowTextBox(cmn::Simulator* simulator, int posX, int posY, int width, std::string text,
		const std::function<void()>& onCharacterCorrect, const std::function<void()>& onCharacterWrong,
		const std::function<void()>& onTextFinished);
	virtual ~FlowTextBox() = default;
	FlowTextBox(const FlowTextBox&) = delete;
	FlowTextBox(FlowTextBox&&) = delete;
	virtual FlowTextBox& operator=(const FlowTextBox&) = delete;
	virtual FlowTextBox& operator=(FlowTextBox&&) = delete;

	void setCursorColor(const Color& color);
	void updateText(std::string&& text);
	void render(int posX, int posY, int width);
	virtual void update(double deltaTime);
	virtual void postUpdate();
	float getCursorX() const { return _cursorX; }
	float calcLowMarkerX() const;
	float calcHighMarkerX() const;
};

class PlayerFlowTextBox : public FlowTextBox
{
public:
	PlayerFlowTextBox(cmn::Simulator* simulator, int posX, int posY, int width, std::string text,
		const std::function<void()>& onCharacterCorrect, const std::function<void()>& onCharacterWrong,
		const std::function<void()>& onTextFinished) :
		FlowTextBox(simulator, posX, posY, width, std::move(text), onCharacterCorrect, onCharacterWrong, onTextFinished)
	{}

	~PlayerFlowTextBox() override = default;
	void update(double deltaTime) override;
	void postUpdate() override;
};

class NPCFlowTextBox : public FlowTextBox
{
private:
	static constexpr double averageCharsPerWord = 8.;
	static constexpr double wordsPerMinute = 60.;
	static constexpr double typingSpeed = 1./(wordsPerMinute * averageCharsPerWord / 60.);
	static constexpr int accuracy_in_percent = 50;
	std::queue<int> _simulatedInput;
	std::mutex _lockSimulatedInput;
	cmn::Cooldown<double> _cooldown;
	std::random_device _randomness;
	std::uniform_int_distribution<int> _distribution;

	int _npcId;

public:
	NPCFlowTextBox(cmn::Simulator* simulator, int posX, int posY, int width, std::string text,
		const std::function<void()>& onCharacterCorrect, const std::function<void()>& onCharacterWrong,
		const std::function<void()>& onTextFinished);
	~NPCFlowTextBox() override = default;
	NPCFlowTextBox(const NPCFlowTextBox&) = delete;
	NPCFlowTextBox(NPCFlowTextBox&&) = delete;
	NPCFlowTextBox& operator=(const NPCFlowTextBox&) = delete;
	NPCFlowTextBox& operator=(NPCFlowTextBox&&) = delete;

	void update(double deltaTime) override;
	void postUpdate() override;
};
