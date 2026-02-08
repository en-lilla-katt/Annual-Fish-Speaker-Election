#pragma once
#include <raylib.h>
#include <vector>

#include <common/simulation/Simulator.h>

extern Music musicMainMenu;
extern Music music2MainMenu;
extern cmn::Simulator simulator;
extern std::vector<Texture2D> portraits;
extern std::vector<Music> speeches;
extern Font gameFont;

void setup();
void teardown();
