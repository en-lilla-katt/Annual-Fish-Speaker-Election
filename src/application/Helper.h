#pragma once
#include <raylib.h>
#include <algorithm>
#include <vector>

#include "Constants.h"

consteval int calcFlowBoxWidth()
{
	return std::min(screenWidth * 3 / 4 - 140, 1100);
}

int chooseNPC(const std::vector<int>& exclude);
void DrawPlaceHolderRectangle(int posX, int posY, int width, int height);
void DrawPortrait(int posX, int posY, int portraitSize, Texture2D& texture);
void DrawWinnerSign(int posX, int posY);
float calcTextWidth(Font font, const char *text, float fontSize, float spacing);
