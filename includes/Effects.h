#pragma once
#include "Includes.h"
#include "Hero.h"
#include "Enemy.h"

typedef short int sint;

class Enemy;
class Hero;

class Effect
{
public:

	Effect(int duration);
	virtual ~Effect() = 0;

	virtual void EffectApplyOnEnemy(Enemy& enemy, int damage) {};
	virtual void EffectApplyOnHero(Hero& Hero) {};

	bool isFinished() const;

protected:
	sint turnsDuration;
	bool isFirstApply = true;

};

//Dark_Elf SuperAttack effect
class BleedingEffect : public Effect
{
public:
	BleedingEffect(int duration);
	~BleedingEffect();

	void EffectApplyOnEnemy(Enemy& enemy, int damage) override;

private:
	const sint BleedingDamage = 15;
};

class BattleRage : public Effect
{
public:
	BattleRage(int duration);
	~BattleRage();

	void EffectApplyOnHero(Hero& Hero) override;

private:
	int _OriginalAttack = 0;
};

class GodsMercy : public Effect
{
public:
	GodsMercy(int duration);
	~GodsMercy();

	void EffectApplyOnHero(Hero& Hero) override;
};

class WeaknessShadow : public Effect
{
public:
	WeaknessShadow(int duration);
	~WeaknessShadow();

	void EffectApplyOnEnemy(Enemy& enemy, int damage) override;

private:
	int _OriginalAttack = 0;
};