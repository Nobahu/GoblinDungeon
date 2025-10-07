#include "Includes.h"
#include "Game.h"

using namespace std;

Game::Game() {};
Game::~Game() {};

// Menu
void Game::Menu() {
    while (true) {
        system("cls");
        cout << "1. Trial level\n" << "2. Play\n" << "3. About\n" << "4. Exit\n";
        int UserChoice;

        if (cin >> UserChoice) {
            switch (UserChoice) {
            case 1:
                trialLevel();
                break;
            case 2:
                History();
                return;
            case 3:
                About();
                break;
            case 4:
                GameExit();
                return;
            }
        }
        else {
            cin.clear();
        }
        cin.ignore(10000, '\n');
    }
}
void Game::About() const
{
    system("cls");
    cout << "1. Game info\n" << "2. Heroes and description\n" << "3. About developer\n" << "4. Menu\n";

    int UserChoice;

    if (cin >> UserChoice) {
        switch (UserChoice) {
        case 1:
            GameInfo();
            return;
        case 2:
            HeroesDescription();
            break;
        case 3: AboutDeveloper();
            return;
        case 4:
            return;
        }
    }
    else {
        cin.clear();
    }
    cin.ignore(10000, '\n');

}
void Game::GameExit() const
{
    system("cls");
    cout << "Goodbye!\n";
    exit(0);

}

// About
void Game::GameInfo() const
{
    system("cls");
    cout << "#####################\n";
    cout << "# GoblinDungeon #\n";
    cout << "#####################\n";

    cout << "This game is about a hero who goes to Vanderloft to find an ancient treasure.\n" << "In this game, you will find levels of different difficulty levels, full of goblin enemies\n";

    cout << "Press enter to go back ...\n";
    cin.ignore();
}
void Game::HeroesDescription() const
{
    system("cls");
    cout << "Orc\n";
    cout << "Character class: Tank\n";
    cout << "Characteristics: 150 HP, 20 Armor, 20 Attack\n";
    cout << "SuperAbility: Battle Rage - for the next 2 turns, attack damage is increased by 30%\n";
    cout << endl;
    cout << "Elf\n";
    cout << "Character class: Magician\n";
    cout << "Characteristics: 100 HP, 15 Armor, 30 Attack\n";
    cout << "SuperAbility: Weakness Shadow - for the next 2 turns, enemy attack damage is reduced by 50%\n";
    cout << endl;
    cout << "Dark elf\n";
    cout << "Character class: Damage dealer\n";
    cout << "Characteristics: 130 HP, 30 Armor, 20 Attack\n";
    cout << "SuperAbility: Haemorrhage - apply bleeding to the enemy for 3 turns (1 - attack with additional damage, 2 and 3 - passive damage)\n";
    cout << endl;
    cout << "Paladin\n";
    cout << "Character class: Tank\n";
    cout << "Characteristics: 120 HP, 40 Armor, 20 Attack\n";
    cout << "SuperAbility: God's Mercy - on the current turn, armor is fully restored, the next 2 turns are restored by 5% of you HP\n";

    cout << "Press enter to go back ...\n";
    cin.ignore();
}
void Game::AboutDeveloper() const
{
    system("cls");
    cout << "This game was developed by Nobahu\n";
    cout << "Nobahu is my nickname. My real name is Alexandr. I am a 3rd year undergraduate student at TSU\n";
    cout << "Thank you for your attention to my first project!\n";

    cout << "Press enter to go back ...\n";
    cin.ignore();


}

// Game
void Game::History()
{
    system("cls");

    cout << "#################################" << endl;
    cout << "# Welcome to the new Adventure! #" << endl;
    cout << "#################################" << endl;

    cout << endl;

    cout << "You are a lone traveler who sets out for Vardenloft in search of Marika's long-forgotten treasure\n";
    cout << "The journey is not short, and you will encounter many dangers along the way, such as goblins.\n";
    cout << "I wish you luck, Vardenloft is waiting you!\n";
    cin.ignore();

    Start();
}
void Game::Start()
{
    cout << "To start the game press enter ...\n";
    cin.ignore();

    Level();
}
void Game::EnemyMeeting() const
{
	cout << "On your way, you encountered a band of goblins. They wish to take your life. Fight them!\n";
}

void Game::DrawBattleStatusBars(Hero& hero, Enemy& enemy) {


    const int width = 10;

    if (hero._CurrentHP <= 0 or enemy._CurrentHP <= 0) {
        return;
    }

    int heroHPFilled = (hero._CurrentHP * width) / max(1, hero._HP);
    int heroArmorFilled = (hero._CurrentArmor * width) / max(1, hero._Armor);
    int enemyHPFilled = (enemy._CurrentHP * width) / max(1, enemy._HP);
    int enemyArmorFilled = (enemy._CurrentArmor * width) / max(1, enemy._Armor);

    // Вывод HP (герой и враг в одной строке)
    cout << "Your HP: [";
    for (int i = 0; i < width; ++i) cout << (i < heroHPFilled ? '|' : ' ');
    cout << "] " << hero._CurrentHP << "/" << hero._HP;

    cout << "                                                   ";    

    cout << "   Enemy HP: [";
    for (int i = 0; i < width; ++i) cout << (i < enemyHPFilled ? '|' : ' ');
    cout << "] " << enemy._CurrentHP << "/" << enemy._HP << endl;

    // Вывод Armor (герой и враг в одной строке)
    cout << "Armor: [";
    for (int i = 0; i < width; ++i) cout << (i < heroArmorFilled ? '#' : ' ');
    cout << "] " << hero._CurrentArmor << "/" << hero._Armor;

    cout << "                                                         ";

    cout << "   Enemy Armor: [";
    for (int i = 0; i < width; ++i) cout << (i < enemyArmorFilled ? '#' : ' ');
    cout << "] " << enemy._CurrentArmor << "/" << enemy._Armor << endl;
}
unique_ptr<Hero> Game::HeroPicking()
{

    cout << "Pick your character:\n" << "1. Orc\n2. Elf\n3. Dark Elf\n4. Paladin\n\n" << "Your choice: ";
    // switch-case character choose
    while (true) {

        cin >> characterPick;

        if (characterPick >= 1 && characterPick <= 4) {
            cout << "Your character name: ";
            cin >> characterName;

            switch (characterPick) {
            case 1: return make_unique<Orc>(characterName);
            case 2: return make_unique<Elf>(characterName);
            case 3: return make_unique<Dark_Elf>(characterName);
            case 4: return make_unique<Paladin>(characterName);
            }
        }

        cout << "Invalid choice! Please try again.\n";
        cin.clear();
        cin.ignore(10000, '\n');
    }
}
int Game::ActionSelection(Enemy& enemy, Hero& hero,int turnsCounter)
{
    int UserChoice;

    while (true)
    {
        cin >> UserChoice;

        if (UserChoice >= 1 and UserChoice <= 4)
        {
            switch (UserChoice)
            {
            case 1: character->Attack(enemy); return UserChoice;;
            case 2: character->HPRegeneration(); return UserChoice;;
            case 3:
                if (turnsCounter >= character->SuperAttackCooldown) {
                    character->SuperAttack(enemy, *character);
                    return UserChoice;;
                }
                else {
                    cout << "SuperAbility cooldown!\n";
                    break;
                }
            case 4: cout << "You ran, Loser!" << endl; break;
            }
        }
    }

}

void Game::trialLevel()
{
    int turnsCounter = 0;

    cout << "Welcome to tiral level!\n";
    cout << "Here you will learn the basic mechanics of the game.\n";
    cout << "Press enter co continue ...\n";
    cin.ignore();
    system("cls");

    cout << "Here you can peak your hero!\n";
    cout << "Each character has its own advantages and disadvantages, so you need to choose wisely.\n";
    cout << endl;

    character = HeroPicking();

    vector<Enemy*> EnemyList = { new Goblin(), new Goblin() };

    system("cls");

    cout << "Here you can see your hero mechanics. Look!\n\n";
    cout << "1. Attack - Basic damage to enemy\n";
    cout << "2. Heal - Restore health when HP is low\n";
    cout << "3. SuperAbility - Unique skill (5-turn cooldown)\n";
    cout << "4. Run - Escape from battle\n\n";

    cout << "Press enter to practice with 2 goblins...\n";

    cin.ignore();
    cin.ignore();

    for (Enemy* enemy : EnemyList) {
        system("cls");

        cout << "#############################################\n";
        cout << "You fight with enemy: " << typeid(*enemy).name() << "\n";
        cout << "#############################################\n";

        cout << endl;

        cout << "1. Attack\n" << "2. Heal\n" << "3. SuperAbility\n" << "4. Run\n" << endl;

        while (enemy->getHP() > 0 and character->getHP() > 0) {

            turnsCounter++;

            DrawBattleStatusBars(*character, *enemy);
            cout << endl;

            sint UserChoice = ActionSelection(*enemy, *character, turnsCounter);

            enemy->processEffectOnEnemy(character->_Attack); //Костыль, вынес _Attack в public область класса Hero
            character->processEffectOnHero();

            if (UserChoice == 3) {
                turnsCounter = 0;
            }

            if (UserChoice == 4) {
                break;
            }

            if (enemy->getHP() > 0) {
                enemy->Attack(*character);
            }
        }

        if (enemy->getHP() <= 0) {
            enemy->EnemyDeath(); cout << endl;
            cout << "Press enter to continue...";
            cin.ignore();
            cin.get();
        }

        if (character->getHP() <= 0) {
            cout << "You died!\n";
            break;
        }
    }
}

void Game::Level()
{

    int turnsCounter = 0;

    character = HeroPicking();

    vector<Enemy*> EnemyList = { new Goblin(), new Shaman(), new Boss()};

    system("cls");

    for (Enemy* enemy : EnemyList) {
        system("cls");

        if (dynamic_cast<Boss*>(enemy)) {
            character->_CurrentHP = character->_HP;
            character->_CurrentArmor = character->_Armor;
        }

        cout << "#############################################\n";
        cout << "You fight with enemy: " << typeid(*enemy).name()<< "\n";
        cout << "#############################################\n";

        cout << "1. Attack\n" << "2. Heal\n" << "3. SuperAbility\n" << "4. Run\n" << endl;

        while (enemy->getHP() > 0 and character->getHP() > 0) {

            turnsCounter++;

            DrawBattleStatusBars(*character, *enemy);
            cout << endl;

            sint UserChoice = ActionSelection(*enemy,*character,turnsCounter);

            enemy->processEffectOnEnemy(character->_Attack); //Костыль, вынес _Attack в public область класса Hero
            character->processEffectOnHero();

            if (UserChoice == 3) {
                turnsCounter = 0;
            }

            if (UserChoice == 4) {
                break;
            }

            if (enemy->getHP() > 0) {
                enemy->Attack(*character);
            }
        }

        if (enemy->getHP() <= 0) {
            enemy->EnemyDeath(); cout << endl;
            cout << "Press enter to continue...";
            cin.ignore();
            cin.get();
        }

        if (character->getHP() <= 0) {
            cout << "You died!\n";
            break;
        }
    }
}
