#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <memory>


using namespace std;
class Enemy;
class Weapon;
class Player;
class Player
{
public:
    string name;
    int Health = 200;
    int Level = 1;
    int weapon_damage = 0;
    int enemies_defeated = 0;
    int XP = 0;
    bool alive = true;

    void attack(Enemy& enemy);
    void enemyAttack(Enemy& enemy);
    void gainXP(int enemies_defeated, Weapon& weapon);
    
};
class Enemy
{
public:
    string Type;
    int Health;
    int Level;
    int Damage;
    int strength_damage;
    bool alive = true;

    void attackPlayer(Player& player);
};
class Weapon
{
public:
    string Type;
    
    int Damage;
    
};

class Goblin : public Enemy
{
public:
    Goblin()
    {
        Type = "Goblin";
        Health = 100;
        Level = 1;      
        strength_damage = 5;
        Damage = 8;
    }
};
class Orc : public Enemy
{
public:
    Orc()   
    {
        Type = "Orc";
        Health = 150;
        Level = 5;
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
        Level = 3;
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
        
        Damage = 20;
        
    }
};  

class Bow : public Weapon
{
public:
    Bow()
    {
        Type = "Bow";
        
        Damage = 15;
        
    }
};
class Staff : public Weapon
{
public:
    Staff()
    {
        Type = "Staff";
        
        Damage = 10;
        
    }
};  
class katana : public Weapon
{
public:
    katana()
    {
        Type = "Katana";
        
        Damage = 25;
        
    }
};
void Enemy::attackPlayer(Player& player)
    {
        player.Health -= Damage;
        cout << Type << " attacks " << player.name << " for " << Damage << " damage!" << endl;
        if (player.Health <= 0)
        {
            player.alive = false;
            cout << player.name << " has been defeated!" << endl;
        }
    }
void Player::attack(Enemy& enemy)
{
    int totalDamage = weapon_damage;
    enemy.Health -= totalDamage;
    cout << name << " attacks " << enemy.Type << " for " << totalDamage << " damage!" << endl;
    if(enemy.Health <= 0)
    {
        enemy.alive = false;
        cout << enemy.Type << " has been defeated!" << endl;
        enemies_defeated++;
            
    }
}
void Player::enemyAttack(Enemy& enemy)
{
    Health -= enemy.Damage;
    cout << enemy.Type << " attacks " << name << " for " << enemy.Damage << " damage!" << endl;
    if (Health <= 0)
    {
        alive = false;
        cout << name << " has been defeated!" << endl;
    }
}

void Player::gainXP(int enemies_defeated, Weapon& weapon)
{
    int amount = enemies_defeated * 10; // Each enemy defeated gives 10 XP
    XP += amount;
    cout << name << " gains " << amount << " XP!" << endl;
    if (XP >= 100)
    {
        weapon.Damage *= 1.5; // Increase weapon damage
        Level++;
        XP -= 100;
        cout << name << " leveled up to Level " << Level << "!" << endl;
    }
}

void displayPlayerStats(const Player& player)
{
    cout << "Player Stats:" << endl;
    cout << "Name: " << player.name << endl;
    cout << "Health: " << player.Health << endl;
    cout << "Level: " << player.Level << endl;
    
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
void selectWeapon(Player& player, vector <unique_ptr<Weapon>>& weapons)// weapons is used as a pointer thus we use the '->' operator to access the members of the Weapon class
{//the & is used to pass the player object by reference, allowing us to modify its attributes directly
    //and the & is used to pass the weapons vector by reference, allowing us to modify its contents directly
    for(int i = 0; i < weapons.size(); i++)
    {
        cout << i + 1 << ". " << weapons[i]->Type << " (Damage: " << weapons[i]->Damage << ")" << endl;
    }
    int weaponIndex;
    cout << "Select a weapon by entering the corresponding number: ";
    cin >> weaponIndex;
    weaponIndex--; // Adjust for 0-based index

    Weapon& weapon = *weapons[weaponIndex];
    player.weapon_damage = weapon.Damage;
    cout << "You have selected the " << weapon.Type << "!" << endl;
    cout << "Your weapon damage is now: " << player.weapon_damage << endl;
}
void selectEnemy(vector <unique_ptr<Enemy>>& enemies)// enemies is used as a pointer thus we use the '->' operator to access the members of the Enemy class
{
    
    int enemyIndex = rand() % enemies.size();

    Enemy& enemy = *enemies[enemyIndex];//the * is used to dereference the unique_ptr and access the actual Enemy object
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

    srand(time(0));

    Player player;
    vector<unique_ptr<Weapon>> weapons;
    vector<unique_ptr<Enemy>> enemies;

    // Initialize player
    string playerName;
    cout << "Enter your character's name: ";
    getline(cin, playerName);
    player.name = playerName;
    player.Health = 100;
    player.Level = 1;
    player.weapon_damage = 0;
    player.XP = 0;

    // Initialize weapons
    weapons.push_back(make_unique<Sword>());
    weapons.push_back(make_unique<Bow>());
    weapons.push_back(make_unique<Staff>());
    weapons.push_back(make_unique<katana>());

    // Initialize enemies
    enemies.push_back(make_unique<Goblin>());
    enemies.push_back(make_unique<Orc>());
    enemies.push_back(make_unique<Zombie>());

    

    // Main game loop
    while (alive(player))
    {
        Weapon& wepn = *weapons[0]; // Placeholder for selected weapon
        selectWeapon(player, weapons); // Placeholder for actual weapon selection
        for(int i = 0; i < weapons.size(); i++)
        {
            if (player.weapon_damage == weapons[i]->Damage)
            {
                cout << "You have selected the " << weapons[i]->Type << "!" << endl;
                wepn = *weapons[i]; // Store the selected weapon for later use
                break;
            }
        }
        Enemy& enemy = *enemies[rand() % enemies.size()]; // Randomly select an enemy

        displayPlayerStats(player);

        cout<<"Enemy attacks first!"<<endl;
        cout<<"===================================="<<endl;
        displayEnemyStats(enemy);
        cout<<"===================================="<<endl;
        player.enemyAttack(enemy);
        cout<<"===================================="<<endl;
        displayPlayerStats(player);
        cout<<"Press 'A' to attack the enemy: ";
        char choice;
        cin >> choice;
        if (choice == 'A' || choice == 'a')
        {
            player.attack(enemy);
            if (!enemy.alive)
            {
                player.gainXP(player.enemies_defeated, wepn); // Placeholder for actual weapon used
                cout << "You have defeated the " << enemy.Type << "!" << endl;
                cout << "You have gained XP!" << endl;
                cout << "Your current XP: " << player.XP << endl;
            }
            else
            {
                cout << "The " << enemy.Type << " is still alive!" << endl;
                player.enemyAttack(enemy);
                cout<<"===================================="<<endl;
                cout<<"Press 'D' to finish the enemy: ";
                char choice;
                cin >> choice;
                if (choice == 'D' || choice == 'd')
                {
                    player.attack(enemy);
                    if (!enemy.alive)
                    {
                        player.gainXP(player.enemies_defeated, wepn); // Placeholder for actual weapon used
                        cout << "You have defeated the " << enemy.Type << "!" << endl;
                        cout << "You have gained XP!" << endl;
                        cout << "Your current XP: " << player.XP << endl;
                    }
                    else
                    {
                        cout << "The " << enemy.Type << " is still alive!" << endl;
                        enemy.attackPlayer(player);
                    }
                }
                else
                {
                    cout << "You chose not to attack the enemy." << endl;
                    enemy.attackPlayer(player);
                    while(alive(player) && enemy.alive)
                    {
                        cout << "Press 'A' to attack the enemy: ";
                        char choice;
                        cin >> choice;
                        if (choice == 'A' || choice == 'a')
                        {
                            player.attack(enemy);
                            if (!enemy.alive)
                            {
                                player.gainXP(player.enemies_defeated, wepn); // Placeholder for actual weapon used
                                cout << "You have defeated the " << enemy.Type << "!" << endl;
                                cout << "You have gained XP!" << endl;
                                cout << "Your current XP: " << player.XP << endl;
                            }
                            else
                            {
                                cout << "The " << enemy.Type << " is still alive!" << endl;
                                enemy.attackPlayer(player);
                            }
                        }
                        else
                        {
                            cout << "You chose not to attack the enemy." << endl;
                            enemy.attackPlayer(player);
                        }
                }

            }



        
        }
        }
        else
        {
            cout << "You chose not to attack the enemy." << endl;
            enemy.attackPlayer(player);
            while(alive(player) && enemy.alive)
            {
                cout << "Press 'A' to attack the enemy: ";
                char choice;
                cin >> choice;
                if (choice == 'A' || choice == 'a')
                {
                    player.attack(enemy);
                    if (!enemy.alive)
                    {
                        player.gainXP(player.enemies_defeated, wepn); // Placeholder for actual weapon used
                        cout << "You have defeated the " << enemy.Type << "!" << endl;
                        cout << "You have gained XP!" << endl;
                        cout << "Your current XP: " << player.XP << endl;
                    }
                    else
                    {
                        cout << "The " << enemy.Type << " is still alive!" << endl;
                        enemy.attackPlayer(player);
                    }
                }
                else
                {
                    cout << "You chose not to attack the enemy." << endl;
                    enemy.attackPlayer(player);
                }
            }
        }
    }
    return 0;
}