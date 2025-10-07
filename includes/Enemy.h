#pragma once
#include "Includes.h"
#include "Hero.h"
#include "Effects.h"
#include "Game.h"

using namespace std;

typedef short int sint;

class Hero;
class Effect;

class Enemy
{
public:
    Enemy(int hp, int attack, int armor);
    virtual ~Enemy();
    virtual void Attack(Hero& hero) = 0;
    virtual void Taunt() = 0;
    virtual void TakeDamage(int damage);

    void AddEffect(unique_ptr<Effect> effect);
    void processEffectOnEnemy(int damage);

    int getHP() const;
    int getArmor() const;
    void EnemyDeath();

    //Encapsulation violation
    int _Attack;
    int _HP;
    int _CurrentHP;
    int _Armor;
    int _CurrentArmor;

protected:
    vector<unique_ptr<Effect>> activeEffectsOnEnemy;

};

class Goblin : public Enemy
{
public:
    Goblin();
    ~Goblin();

    void Taunt();

    void Attack(Hero& hero) override;

};

class Shaman : public Enemy
{
public:

    Shaman();
    ~Shaman();

    void Taunt();

    void Attack(Hero& hero) override;
};

class Boss : public Enemy
{
public:

    Boss();
    ~Boss();

    void Taunt();

    void Attack(Hero& hero) override;

    bool isSuperAttack(double SuperAttackChance);

private:
    double SuperAttackChance = 0;
};
