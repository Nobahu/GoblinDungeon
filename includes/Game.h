#pragma once

#include "Includes.h"
#include "Hero.h"
#include "Enemy.h"
#include "Effects.h"

using namespace std;

typedef short int sint;

class Hero;
class Enemy;
class Effect;

class Game
{
public:

	Game();
	~Game();

	void Menu();
	void About() const;
	void GameExit() const;

	void GameInfo() const;
	void HeroesDescription() const;
	void AboutDeveloper() const;

	void History();
	void Start();

	void DrawBattleStatusBars(Hero& hero, Enemy& enemy);

	void EnemyMeeting() const;

	unique_ptr<Hero> HeroPicking();

	int ActionSelection(Enemy& enemy, Hero& hero,int turnsCounter);

	void trialLevel();

	void Level();

private:
	sint level = 1;
	unique_ptr<Hero> character;
	int characterPick;
	string characterName;
};