#pragma once
#include "Includes.h"
#include "Enemy.h"
#include "Effects.h"
#include "Game.h"

using namespace std;

typedef short int sint;

const sint RegenerationPoints = 60;

class Enemy;
class Effect;

class Hero
{
public:

    Hero(int hp, int attack, int armor);
    virtual ~Hero();

    //Attack functions
    virtual void Attack(Enemy& enemy) = 0;
    virtual void SuperAttack(Enemy& enemy, Hero& hero) = 0;
    bool isCrit(double critChance);

    //HP functions
    virtual void HPRegeneration();
    void Death() const;
    int getHP() const;

    //Armor functions
    virtual void ArmorRegeneration();
    int getArmor() const;

    virtual void Taunt() = 0;
    void TakeDamage(int damage);

    void AddEffect(unique_ptr<Effect> effect);
    void processEffectOnHero();

    //Encapsulation violation
    int _Attack;
    int _HP;
    int _CurrentHP;
    int _Armor;
    int _CurrentArmor;
    int SuperAttackCooldown = 5;

protected:
    double _CritChance = 0;
    vector<unique_ptr<Effect>> activeEffectsOnHero;
};

class Orc : public Hero
{
public:
    Orc(const string& name);
    ~Orc();

    void Taunt() override;

    void Attack(Enemy& enemy) override;
    void SuperAttack(Enemy& enemy, Hero& hero) override;

private:
    string Name;
};

class Elf : public Hero
{
public:

    Elf(const string& name);
    ~Elf();

    void Taunt();

    void Attack(Enemy& enemy) override;
    void SuperAttack(Enemy& enemy, Hero& hero) override;

private:
    string Name;
};

class Dark_Elf : public Hero
{
public:

    Dark_Elf(const string& name);
    ~Dark_Elf();

    void Taunt();

    void Attack(Enemy& enemy) override;
    void SuperAttack(Enemy& enemy, Hero& hero) override;

private:
    string Name;
};

class Paladin : public Hero
{
public:

    Paladin(const string& name);
    ~Paladin();

    void Taunt();

    void Attack(Enemy& enemy) override;
    void SuperAttack(Enemy& enemy, Hero& hero) override;

private:
    string Name;
};