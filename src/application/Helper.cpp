#include "Helper.h"
#include "Constants.h"
#include <algorithm>
#include <cassert>
#include <random>

#include "Application.h"
#include "Game.h"

int chooseNPC(const std::vector<int>& exclude)
{
	static std::random_device rand;
	static std::uniform_int_distribution<int> dist(0, houses.size() - 1);

	for (int i = 0; i < 1000; ++i)
	{
		const int candidate = dist(rand);
		if (std::ranges::find(exclude, candidate) == exclude.end())
			return candidate;
	}
	throw std::runtime_error("Error: Choosing a random candidate failed.");
}

void DrawPlaceHolderRectangle(int posX, int posY, int width, int height)
{
	constexpr int margin = 5;
	DrawRectangle(posX, posY, width, height, BLACK);
	DrawRectangle(posX + margin, posY + margin, width - 2 * margin, height - 2 * margin, WHITE);
	DrawTextEx(gameFont, "Place\nholder", Vector2(posX + margin * 2, posY + margin * 2), 20, 1, BLACK);
}

void DrawPortrait(int posX, int posY, int portraitSize, Texture2D& texture)
{
	constexpr int margin = 5;
	DrawCircle(posX + portraitSize / 2, posY + portraitSize / 2, portraitSize / 2, BLACK);
	DrawCircle(posX + portraitSize / 2, posY + portraitSize / 2, portraitSize / 2 - margin * 2, BLUE);
	Rectangle source(0, 0, texture.width, texture.height);
	Rectangle dest(posX + margin * 2, posY + margin * 2, portraitSize - margin * 4, portraitSize - margin * 4);
	Vector2 origin(0, 0);
	DrawTexturePro(texture, source, dest, origin, 0.f, WHITE);
}

void DrawWinnerSign(int posX, int posY)
{
	// DrawCircle(posX, posY, 100.f, GOLD);
	DrawRectangle(posX + 30 - 5, posY - 80 - 5, 320, 80, GOLD);
	DrawTextEx(gameFont, "Winner!", Vector2(posX + 30, posY - 80), 80, 1, BLACK);
}

float calcTextWidth(Font font, const char *text, float fontSize, float spacing)
{
	if (font.texture.id == 0) font = GetFontDefault();  // Security check in case of not valid font

	int size = TextLength(text);    // Total size in bytes of the text, scanned by codepoints in loop
	float textOffsetX = 0.0f;       // Offset X to next character to draw
	float scaleFactor = fontSize/font.baseSize;         // Character quad scaling factor
	for (int i = 0; i < size;)
	{
		// Get next codepoint from byte string and glyph index in font
		int codepointByteCount = 0;
		int codepoint = GetCodepointNext(&text[i], &codepointByteCount);
		int index = GetGlyphIndex(font, codepoint);

		assert(codepoint != '\n');
		// {
		// 	// NOTE: Line spacing is a global variable, use SetTextLineSpacing() to setup
		// 	textOffsetX = 0.0f;
		// }
		// else
		{
			if (font.glyphs[index].advanceX == 0) textOffsetX += ((float)font.recs[index].width*scaleFactor + spacing);
			else textOffsetX += ((float)font.glyphs[index].advanceX*scaleFactor + spacing);
		}

		i += codepointByteCount;   // Move text bytes counter to next codepoint
	}
	return textOffsetX;
}
