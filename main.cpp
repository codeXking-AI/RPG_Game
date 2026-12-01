#include <iostream>
#include <string>
#include <vector>

using namespace std;
class Player
{
public:
    string name;
    int Health = 200;
    int Level = 1;
    int Damage = 0;
    int weapon_damage = 0;
    int XP = 0;

};
class Enemy
{
public:
    string Type;
    int Health;
    int Level;
    int Damage;
    int strength_damage;
};
class Weapon
{
public:
    string Type;
    int Health;
    int Damage;
    int recovery_XP;
};

class Goblin : public Enemy
{
public:
    Goblin()
    {
        Type = "Goblin";
        Health = 100;
        Level = 1;
        Damage = 10;
        strength_damage = 5;
    }
};
class Orc : public Enemy
{
public:
    Orc()   
    {
        Type = "Orc";
        Health = 150;
        Level = 2;
        Damage = 15;
        strength_damage = 10;
    }
};  
class Zombie : public Enemy
{
public:
    Zombie()
    {
        Type = "Zombie";
        Health = 120;
        Level = 1;
        Damage = 8;
        strength_damage = 3;
    }
};

class Sword : public Weapon
{
public:
    Sword()
    {
        Type = "Sword";
        Health = 100;
        Damage = 20;
        recovery_XP = 10;
    }
};  

class Bow : public Weapon
{
public:
    Bow()
    {
        Type = "Bow";
        Health = 80;
        Damage = 15;
        recovery_XP = 8;
    }
};
class Staff : public Weapon
{
public:
    Staff()
    {
        Type = "Staff";
        Health = 60;
        Damage = 10;
        recovery_XP = 5;
    }
};  
class katana : public Weapon
{
public:
    katana()
    {
        Type = "Katana";
        Health = 90;
        Damage = 25;
        recovery_XP = 15;
    }
};
void displayPlayerStats(const Player& player)
{
    cout << "Player Stats:" << endl;
    cout << "Name: " << player.name << endl;
    cout << "Health: " << player.Health << endl;
    cout << "Level: " << player.Level << endl;
    cout << "Damage: " << player.Damage << endl;
    cout << "Weapon Damage: " << player.weapon_damage << endl;
    cout << "XP: " << player.XP << endl;
}

void displayEnemyStats(Enemy& enemy)
{
    cout << "Enemy Stats:" << endl;
    cout << "Type: " << enemy.Type << endl;
    cout << "Health: " << enemy.Health << endl;
    cout << "Level: " << enemy.Level << endl;
    cout << "Damage: " << enemy.Damage << endl;
    cout << "Strength Damage: " << enemy.strength_damage << endl;
}
void selectWeapon(Player& player, vector <Weapon>& weapons)
{
    for(int i = 0; i < weapons.size(); i++)
    {
        cout << i + 1 << ". " << weapons[i].Type << " (Damage: " << weapons[i].Damage << ")" << endl;
    }
    int weaponIndex;
    cout << "Select a weapon by entering the corresponding number: ";
    cin >> weaponIndex;
    weaponIndex--; // Adjust for 0-based index

    Weapon& weapon = weapons[weaponIndex];
    player.weapon_damage = weapon.Damage;
    cout << "You have selected the " << weapon.Type << "!" << endl;
    cout << "Your weapon damage is now: " << player.weapon_damage << endl;
}
void selectEnemy(vector <Enemy>& enemies)
{
    srand(time(0));
    int enemyIndex = rand() % enemies.size();

    Enemy& enemy = enemies[enemyIndex];
    displayEnemyStats(enemy);
}
bool alive(Player& player)
{
    if (player.Health <= 0)
    {
        
        return false;
    }

    return true;
}
int main()
{
    cout << "=== MY RPG GAME ===" << endl;
    cout << "Welcome, adventurer!" << endl;

    Player player;
    vector<Weapon> weapons;
    vector<Enemy> enemies;

    // Initialize player
    string playerName;
    cout << "Enter your character's name: ";
    getline(cin, playerName);
    player.name = playerName;
    player.Health = 100;
    player.Level = 1;
    player.Damage = 5;
    player.weapon_damage = 0;
    player.XP = 0;

    // Initialize weapons
    weapons.push_back(Sword());
    weapons.push_back(Bow());
    weapons.push_back(Staff());
    weapons.push_back(katana());

    // Initialize enemies
    enemies.push_back(Goblin());
    enemies.push_back(Orc());
    enemies.push_back(Zombie());

    // Main game loop
    while (alive(player))
    {
        cout << "\n--- Main Menu ---" << endl;
        cout << "1. Select Weapon" << endl;
        cout << "2. Select Enemy" << endl;
        cout << "3. Display Player Stats" << endl;
        cout << "4. Quit" << endl;

        int choice;
        cin >> choice;

        switch (choice)
        {
        case 1:
            selectWeapon(player, weapons); // Placeholder for actual weapon selection
            break;
        case 2:
            selectEnemy(enemies);
            break;
        case 3:
            displayPlayerStats(player);
            break;
        case 4:
            cout << "Thanks for playing!" << endl;
            break;
        default:
            cout << "Invalid choice!" << endl;
            break;
        }
    }

    return 0;
}