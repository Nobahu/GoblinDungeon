#include "Includes.h"
#include "Hero.h"

using namespace std;

// Abstract Hero methods
Hero::Hero(int hp, int attack, int armor) : _HP(hp), _Attack(attack), _Armor(armor) { _CurrentHP = hp; _CurrentArmor = armor; };
Hero::~Hero() {};

void Hero::HPRegeneration()
{
    if (_CurrentHP == _HP) {
        cout << "You already have full HP!\n";
    }
    if (_CurrentHP + RegenerationPoints > _HP) {
        _CurrentHP = _HP;
    }
    else {
        _CurrentHP += RegenerationPoints;
    }
}

int Hero::getHP() const
{
    return _CurrentHP;
}

void Hero::Death() const
{
    if (getHP() <= 0) {
        cout << "You died!\n";
    }
}

void Hero::ArmorRegeneration()
{
    _CurrentArmor = _Armor;
}

int Hero::getArmor() const
{
    return _CurrentArmor;
}

void Hero::TakeDamage(int damage)
{
    if (damage <= 0) return;

    // Armor damage
    if (_CurrentArmor > 0) {
        int armorDamage = min(damage, _CurrentArmor);
        _CurrentArmor -= armorDamage;
        damage -= armorDamage;
    }

    // If _CurrentArmor = 0 -> HP damage
    if (damage > 0) {
        _CurrentHP = max(_CurrentHP - damage, 0);
    }
}

bool Hero::isCrit(double critChance)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dist(0, 1);

    if (critChance > dist(gen)) {
        return true;
    }
    return false;

}

void Hero::AddEffect(unique_ptr<Effect> effect)
{
    activeEffectsOnHero.push_back(move(effect));
}

void Hero::processEffectOnHero()
{
    for (auto it = activeEffectsOnHero.begin(); it != activeEffectsOnHero.end();) {
        (*it)->EffectApplyOnHero(*this);

        if ((*it)->isFinished()) {
            it = activeEffectsOnHero.erase(it);
        }
        else {
            ++it;
        }
    }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class Orc methods

Orc::Orc(const string& name) : Name(name), Hero(150, 20, 20) {};
Orc::~Orc() {};

void Orc::Attack(Enemy& enemy)
{
    _CritChance = 0.1;
    if (isCrit(_CritChance)) {
        cout << "Critical damage! You dealt " << static_cast<int>(1.4 * _Attack) << " damage\n";
        enemy.TakeDamage(static_cast<int>(1.4 * _Attack));
    }
    else {
        cout << "You kick this goblin ass for " << _Attack << " damage\n";
        enemy.TakeDamage(_Attack);
    }
}

void Orc::SuperAttack(Enemy& enemy,Hero& hero)
{
    unique_ptr<BattleRage> rage = make_unique<BattleRage>(3); // 2 turns
    hero.AddEffect(move(rage));
}

void Orc::Taunt()
{
    cout << "My name is orc " << Name << " and I'll bit your goblin ass!\n";
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class Elf methods

Elf::Elf(const string& name) : Name(name), Hero(100, 30, 15) {};
Elf::~Elf() {};

void Elf::Attack(Enemy& enemy)
{
    _CritChance = 0.15;
    if (isCrit(_CritChance)) {
        cout << "Critical damage! You dealt " << static_cast<int>(1.4 * _Attack) << " damage\n";
        enemy.TakeDamage(static_cast<int>(1.4 * _Attack));
    }
    else {
        cout << "You splash you magic and deal " << _Attack << " damage\n";
        enemy.TakeDamage(_Attack);
    }

}

void Elf::SuperAttack(Enemy& enemy, Hero& hero)
{
    unique_ptr<WeaknessShadow> bleeding = make_unique<WeaknessShadow>(3); // 2 turns
    enemy.AddEffect(move(bleeding));
}

void Elf::Taunt()
{
    cout << "My name is elf " << Name << " and I can blow you mind!\n";
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class Dark_Elf methods

Dark_Elf::Dark_Elf(const string& name) : Name(name), Hero(130, 30, 20) {};

Dark_Elf::~Dark_Elf() {};

void Dark_Elf::Attack(Enemy& enemy)
{
    _CritChance = 0.2;
    if (isCrit(_CritChance)) {
        cout << "Critical damage! You dealt " << static_cast<int>(1.4 * _Attack) << " damage\n";
        enemy.TakeDamage(static_cast<int>(1.4 * _Attack));
    }
    else {
        cout << "You cut him and deal " << _Attack << " damage\n";
        enemy.TakeDamage(_Attack);
    }


}

void Dark_Elf::SuperAttack(Enemy& enemy, Hero& hero)
{
    unique_ptr<BleedingEffect> bleeding = make_unique<BleedingEffect>(3); // 2 turns
    enemy.AddEffect(move(bleeding));
}

void Dark_Elf::Taunt()
{
    cout << "My name is dark elf " << Name << " split you in a half with my daggers!\n";
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class Paladin methods

Paladin::Paladin(const string& name) : Name(name), Hero(120, 20, 40) {};
Paladin::~Paladin() {};

void Paladin::Attack(Enemy& enemy)
{
    _CritChance = 0.1;
    if (isCrit(_CritChance)) {
        cout << "Critical damage! You dealt " << static_cast<int>(1.4 * _Attack) << " damage\n";
        enemy.TakeDamage(static_cast<int>(1.4 * _Attack));
    }
    else {
        cout << "You kick this goblin ass for " << _Attack << " damage\n";
        enemy.TakeDamage(_Attack);
    }
}

void Paladin::SuperAttack(Enemy& enemy, Hero& hero)
{
    unique_ptr<GodsMercy> mercy = make_unique<GodsMercy>(4); //3 turns
    hero.AddEffect(move(mercy));
}

void Paladin::Taunt()
{
    cout << "My name is Paladin " << Name << ", take my mercy!\n";
}