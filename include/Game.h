#pragma once
#include "Player.h"

enum class GameState { MainMenu, Shop, GameOver, Quit };

Player createHero();

void showMenu();
void showGameOverMenu();
void showShopMenu(const Player& hero);

char inputOption();
void update(char option, GameState& state, Player& hero);




