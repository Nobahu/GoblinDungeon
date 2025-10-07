#include "Includes.h"
#include "Effects.h"

Effect::Effect(int duration) : turnsDuration(duration) {};
Effect::~Effect() {};

bool Effect::isFinished() const
{
	if (turnsDuration <= 0) {
		return true;
	}
	return false;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class BleedingEffect methods (Dark_Elf)

BleedingEffect::BleedingEffect(int duration) : Effect(duration) {};
BleedingEffect::~BleedingEffect() {};

void BleedingEffect::EffectApplyOnEnemy(Enemy& enemy, int damage)
{

	if (isFirstApply) {
		cout << "You use 'Haemorrhage'. It will last for 3 turns!\n";
		enemy.TakeDamage(damage);
		enemy.TakeDamage(BleedingDamage);
		isFirstApply = false;
	}
	else {
		enemy.TakeDamage(BleedingDamage);
	}
	turnsDuration--;
	if (isFinished()) {
		cout << "'Haemorrhage' has gone! \n";
		return;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class BattleRage methods (Orc)

BattleRage::BattleRage(int duration) : Effect(duration) {};
BattleRage::~BattleRage() {};

void BattleRage::EffectApplyOnHero(Hero& hero)
{
	if (isFirstApply) {
		cout << "You use 'Battle Rage'. Your attack power has increased for 2 turns!\n";
		_OriginalAttack = hero._Attack;
		hero._Attack = static_cast<int>(hero._Attack * 1.3);
		isFirstApply = false;
	}

	turnsDuration--;

	if (isFinished()) {
		cout << "'Battle Rage' has gone! \n";
		hero._Attack = _OriginalAttack;
		return;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class GodsMercy methods (Paladin)

GodsMercy::GodsMercy(int duration) : Effect(duration) {};
GodsMercy::~GodsMercy() {};

void GodsMercy::EffectApplyOnHero(Hero& hero)
{
	if (isFirstApply) {
		cout << "You use 'GodsMercy'. You will heal your HP for 2 turns!\n";
		hero._CurrentArmor = hero._Armor;
		isFirstApply = false;
	}
	else {
		hero._CurrentHP = min(static_cast<int>(hero._CurrentHP * 1.05),hero._HP);
	}

	turnsDuration--;

	if (isFinished()) {
		cout << "'GodsMercy' has gone! \n";
		return;
	}
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class WeaknessShadow methods (Elf)

WeaknessShadow::WeaknessShadow(int duration) : Effect(duration) {};
WeaknessShadow::~WeaknessShadow() {};

void WeaknessShadow::EffectApplyOnEnemy(Enemy& enemy,int damage)
{
	if (isFirstApply) {
		cout << "You use 'WeaknessShadow'. Enemy attacks are 50% weaker for 2 turns!\n";
		_OriginalAttack = enemy._Attack;
		enemy._Attack = static_cast<int>(enemy._Attack / 2);
		isFirstApply = false;
	}

	turnsDuration--;

	if (isFinished()) {
		cout << "'WeaknessShadow' has gone! \n";
		enemy._Attack = _OriginalAttack;
		return;
	}
}