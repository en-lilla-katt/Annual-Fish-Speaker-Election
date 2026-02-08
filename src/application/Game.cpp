#include "Game.h"

#include <cassert>
#include <format>
#include <utility>
#include <raylib.h>
#include <raymath.h>

#include "Application.h"
#include "Helper.h"

const std::vector<House> houses
{
	House{
		.schoolSize = 10,
		.name = "Gruffwindor",
		.description =
		"Old House Gruffwindor is the not old at all,\nbut by fish standards quite old. Otherwise they are quite normal.",
		.portraitPath = ASSET_PATH"/pictures/gruffwindor.png",
		.speechPath = ASSET_PATH"/sounds/freesound_community-malegrunt_full-99410.mp3"
	},
	House{
		.schoolSize = 10,
		.name = "Sharkion",
		.description =
		"Proud House Sharkion, often misunderstood,\n is a peaceful lot, however, don't get bloody or they will act... violently so.",
		.portraitPath = ASSET_PATH"/pictures/sharkion.png",
		.speechPath = ASSET_PATH"/sounds/freesound_community-muffled-talking-6161.mp3"
	},
	House{
		.schoolSize = 10,
		.name = "Jelly Fishin",
		.description = "House Jelly, THE FISH OVERLORDS,\ndo not totally want to build a dictatorship ;)",
		.portraitPath = ASSET_PATH"/pictures/jellyfish.png",
		.speechPath = ASSET_PATH"/sounds/freesound_community-reversegibberish-96276.mp3"
	},
	House{
		.schoolSize = 10,
		.name = "The Donald Fish Club",
		.description =
		"The Donald Fish Club, known for its total greatness.\nI know a guy, great guy, who can attest to this.",
		.portraitPath = ASSET_PATH"/pictures/orange_fish.png",
		.speechPath = ASSET_PATH"/sounds/freesound_community-strained-gibberish-103110.mp3"
	},
};

std::string generateText(int houseIndex)
{
	std::string ret;
	switch (static_cast<HouseIndex>(houseIndex))
	{
		case Gruffwindor:
			ret = "listen here you lot i have faced dark wizards defeated sea serpents and survived the chamber of secrets i know what it takes to protect our waters with my wand and my grit i will cast protection charms around our reef vanish the pollution and transfigure this ocean into something magnificent the other candidates they are all splash and no substance vote for me and together we will make magic happen because i did not survive the deep dark lake just to let some minnow run our waters";
			break;
		case Sharkion:
			ret = "yeah i know what you are thinking he is going to eat us but that is exactly why i am the right choice nobody messes with a community led by a shark i will keep the predators out and the prey safe in my teeth are not for you they are for protecting you i am strong i am feared and i get results those other candidates will get pushed around me i push back vote shark sleep safe it is that simple folks";
			break;
		case JellyFISHOVERLORDS:
			ret = "comrades for too long the capitalist fish have hoarded the plankton while working class fish starve under my tentacles we shall collectivize the reef every fish receives equal krill rations my electric stingers will shock enemies of the state into submission together through five year plans and revolutionary zeal we build glorious underwater paradise individual fish mean nothing the school is everything those who oppose will face the gulags of the abyss vote stalin jellyfish for unity strength and inevitable victory";
			break;
		case TheDonaldFishClub:
			ret = "folks i am the best fish in this ocean believe me tiny sure but i have got the biggest heart the best ideas everyone says so i escaped to sydney outsmarted sharks found my dad nobody finds dads like i do these other fish losers total disasters i will build a beautiful reef and make the barracudas pay for it my fins may be small but my wins are huge i am a winner folks always have been vote nemo and together we will make our ocean great again";
			break;
		default:
			throw std::runtime_error("Error: Unimplemented case.");
	}
	return ret;
}

FlowTextBox::FlowTextBox(cmn::Simulator* simulator, const int posX, const int posY, const int width,
	std::string text,
	const std::function<void()>& onCharacterCorrect, const std::function<void()>& onCharacterWrong,
	const std::function<void()>& onTextFinished) :
	Updatable(simulator),
	_posX(posX),
	_posY(posY),
	_width(width),
	_text(),
	_cursorX(posX + width),
	_characterCursor(0),
	_onCharacterCorrect(onCharacterCorrect),
	_onCharacterWrong(onCharacterWrong),
	_onTextFinished(onTextFinished),
	_cursorColor(colorCorrect),
	_done(false),
	_pixelsPerChar()
{
	text.append(" ");
	updateText(std::move(text));
}

void FlowTextBox::setCursorColor(const Color& color)
{
	_cursorColor = color;
}

void FlowTextBox::updateText(std::string&& text)
{
	_text = text;
	_done = false;
	_pixelsPerChar = calcTextWidth(gameFont, _text.c_str(), fontSize, 1) / static_cast<float>(_text.size());
}

void FlowTextBox::render(const int posX, const int posY, const int width)
{
	_posX = posX;
	_posY = posY;
	_width = width;

	constexpr Vector2 cursorSize(fontSize, 20);
	const Vector2 textPos(std::max(calcMinX(), _cursorX), _posY + margin * 2);

	// Draw box
	DrawRectangle(_posX, _posY, _width, boxHeight, BLACK);
	DrawRectangle(_posX + margin, _posY + margin, _width - margin * 2, boxHeight - margin * 2, WHITE);

	// Draw flow text
	DrawTextEx(gameFont, createCurrentText().c_str(), Vector2(textPos.x, textPos.y), fontSize, 1, BLACK);

	// Draw threshold markers
	const Vector2 lowMarkerTopPos(calcLowMarkerX(), _posY + boxHeight - margin / 2);
	DrawTriangle(lowMarkerTopPos, lowMarkerTopPos + Vector2(-markerWidth / 2, markerHeight),
		lowMarkerTopPos + Vector2(markerWidth / 2, markerHeight), lowMarkerColor);
	const Vector2 highMarkerTopPos(calcHighMarkerX(), _posY + boxHeight - margin / 2);
	DrawTriangle(highMarkerTopPos, highMarkerTopPos + Vector2(-markerWidth / 2, markerHeight),
		highMarkerTopPos + Vector2(markerWidth / 2, markerHeight), highMarkerColor);

	// Draw flow direction hint
	const Vector2 flowDirectionHintPos(_posX + _width + margin + 60 / 2, _posY);
	DrawTriangle(flowDirectionHintPos + Vector2(0, -.2f * boxHeight),
		flowDirectionHintPos + Vector2(-50, 1.2f * boxHeight / 2), flowDirectionHintPos + Vector2(0, 1.2f * boxHeight),
		SKYBLUE);

	// Draw current cursor position
	DrawRectangle(textPos.x, textPos.y + fontSize, cursorSize.x, cursorSize.y, _cursorColor);
}

void FlowTextBox::update(const double deltaTime)
{
	_cursorX = std::max(_cursorX - static_cast<float>(deltaTime * _cursorSpeed), calcMinX());
}

std::string replaceSpaceWithBullets(std::string&& text)
{
	// Replace [SPACE] with [•], Unicode(•) :=
	const std::vector<uint8_t> bullet{0xE2, 0x80, 0xA2};
	for (size_t i = 0; i < text.length(); ++i)
	{
		if (text[i] != ' ') continue;
		text.insert_range(std::next(text.begin(), i), bullet);
		i += bullet.size();
		text.erase(i, 1);
	}
	return text;
}

std::string FlowTextBox::createCurrentText() const
{
	if (_done) return "";
	assert(_characterCursor < _text.length());
	const size_t numChars = static_cast<size_t>((calcMaxX() - _cursorX) / _pixelsPerChar);
	return replaceSpaceWithBullets(_text.substr(_characterCursor, std::min(numChars, _text.length() - 1 - _characterCursor)));
	// Ignore race condition on cursor, read-only
}

void FlowTextBox::processCharacter(const int charIn)
{
	if (_done) return;

	assert(_characterCursor < _text.length());
	if (_text[_characterCursor] == static_cast<char>(charIn))
	{
		_cursorX = std::min(_cursorX + _charCorrectCursorBonus, calcMaxX() - 40);
		// No race condition if this function gets only called in postUpdate
		_onCharacterCorrect();
		_characterCursor = std::min(_characterCursor + 1, static_cast<uint32_t>(_text.length() - 1));
		if (_characterCursor + 1 == static_cast<uint32_t>(_text.length()))
		{
			setCursorColor(colorFinished);
			_onTextFinished();
			_done = true;
		}
		else
			setCursorColor(colorCorrect);
	}
	else
	{
		setCursorColor(colorWrong);
		_onCharacterWrong();
	}
}

float FlowTextBox::calcMinX() const
{
	return static_cast<float>(_posX) + margin * 2;
}

float FlowTextBox::calcMaxX() const
{
	return _posX + _width;
}

float FlowTextBox::calcLowMarkerX() const
{
	return _posX + _width / 2 - 40;
}

float FlowTextBox::calcHighMarkerX() const
{
	return _posX + _width / 10 * 9 - 40;
}

void FlowTextBox::postUpdate()
{}

void PlayerFlowTextBox::update(const double deltaTime)
{
	FlowTextBox::update(deltaTime);
}

void PlayerFlowTextBox::postUpdate()
{
	while (const int charIn = GetCharPressed())
	{
		processCharacter(charIn);
	}
}

NPCFlowTextBox::NPCFlowTextBox(cmn::Simulator* simulator, int posX, int posY, int width, std::string text,
	const std::function<void()>& onCharacterCorrect, const std::function<void()>& onCharacterWrong,
	const std::function<void()>& onTextFinished) :
	FlowTextBox(simulator, posX, posY, width, std::move(text), onCharacterCorrect, onCharacterWrong, onTextFinished),
	_cooldown(typingSpeed),
	_distribution(1, 100)
{
	static int cnt = 0;
	_npcId = cnt++;
	std::cout << std::format("DEBUG> Cooldown input for NPC {}: {}\n", _npcId, _cooldown.getCooldown());
}

void NPCFlowTextBox::update(const double deltaTime)
{
	FlowTextBox::update(deltaTime);
	if (_cooldown.fireOnReadyUpdate(deltaTime))
	{
		int keyGuess{};
		if (_distribution(_randomness) >= 100 - accuracy_in_percent)
		{
			// guess correct
			keyGuess = _text[_characterCursor];
		}
		else
		{
			// guess wrong
			keyGuess = _text[_characterCursor] + 1;
		}
		if (_simulatedInput.size() < 1024)
		{
			std::unique_lock lock(_lockSimulatedInput);
			_simulatedInput.push(keyGuess);
		}
	}
}

void NPCFlowTextBox::postUpdate()
{
	while (!_simulatedInput.empty())
	{
		const int charIn = _simulatedInput.front(); {
			std::unique_lock lock(_lockSimulatedInput);
			_simulatedInput.pop();
		}
		processCharacter(charIn);
	}
}
