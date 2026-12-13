#pragma once
#include "Player.h"

enum class GameState { MainMenu, GameOver, Quit };

Player createHero();

void showMenu();
void showGameOverMenu();

char inputOption();
void update(char option, GameState& state, Player& hero);




