#include "Includes.h"
#include "Enemy.h"

// Abstract class Enemy methods

Enemy::Enemy(int hp, int attack, int armor) : _HP(hp), _Attack(attack), _Armor(armor) { _CurrentHP = hp; _CurrentArmor = armor; };

Enemy::~Enemy() {};

void Enemy::TakeDamage(int damage)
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

void Enemy::AddEffect(unique_ptr<Effect> effect)
{
    activeEffectsOnEnemy.push_back(move(effect));
}

void Enemy::processEffectOnEnemy(int damage)
{
    for (auto it = activeEffectsOnEnemy.begin(); it != activeEffectsOnEnemy.end();) {
        (*it)->EffectApplyOnEnemy(*this, damage);

        if ((*it)->isFinished()) {
            it = activeEffectsOnEnemy.erase(it);
        }
        else {
            ++it;
        }
    }
}

int Enemy::getHP() const
{
    return _CurrentHP;
}

int Enemy::getArmor() const
{
    return _CurrentArmor;
}

void Enemy::EnemyDeath()
{
    cout << "Your enemy was defeated!\n";
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class Goblin methods

Goblin::Goblin() : Enemy(70, 10, 20) {};
Goblin::~Goblin() {};

void Goblin::Taunt()
{
    cout << "I'm goblin and I'll take you life!\n";
}

void Goblin::Attack(Hero& hero)
{
    cout << "Goblin kick you on " << _Attack << " damage\n";
    hero.TakeDamage(_Attack);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class Shaman mathods

Shaman::Shaman() : Enemy(80, 20, 0) {};
Shaman::~Shaman() {};

void Shaman::Taunt()
{
    cout << "I'm shaman and and my magic is beyond the reach of mere mortals!\n";
}

void Shaman::Attack(Hero& hero)
{
    cout << "Shaman kick you on " << _Attack << " damage\n";
    hero.TakeDamage(_Attack);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// class Boss methods

Boss::Boss() : Enemy(300, 25, 0) {};
Boss::~Boss() {};

void Boss::Taunt()
{
    cout << "Accept your fate, mortal. I am coming for you!\n";
}

void Boss::Attack(Hero& hero)
{
    SuperAttackChance = 0.1;
    if (isSuperAttack(SuperAttackChance)) {
        cout << "The boss launched a furious attack on " << 2 * _Attack << " damage\n";
        hero.TakeDamage(2 * _Attack);
    }
    else {
        cout << "Boss kick you on " << _Attack << " damage\n";
        hero.TakeDamage(_Attack);
    }
}

bool Boss::isSuperAttack(double SuperAttackChance)
{
    random_device rd;
    mt19937 gen(rd());
    uniform_real_distribution<> dist(0, 1);

    if (SuperAttackChance > dist(gen)) {
        return true;
    }
    return false;
}