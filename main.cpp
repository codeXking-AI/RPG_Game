#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <memory>
#include <iomanip>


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
    void gainHealth();
    
};
class Enemy
{
public:
    virtual ~Enemy() = default; // Virtual destructor for proper cleanup of derived classes
    string Type;
    int Health;
    int reset_Health;
    
    int Level;
    int Damage;
    int strength_damage;
    bool alive = true;

    //void attackPlayer(Player& player);
    void reset();
    
};
class Weapon
{
public:
    virtual ~Weapon() = default; // Virtual destructor for proper cleanup of derived classes
    string Type;
    
    int Damage;
    void increaseDamage();
    
    
};

class Goblin : public Enemy
{
public:
    Goblin()
    {
        reset_Health = 35;
        Type = "Goblin";
        Health = 35;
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
        reset_Health = 50;
        Type = "Orc";
        Health = 50;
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
        reset_Health = 35;
        Type = "Zombie";
        Health = 35;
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
class Mace: public Weapon
{
public:
    Mace()
    {
        Type = "Mace";
        Damage = 30;
    }
};
/*void Enemy::attackPlayer(Player& player)
    {
        player.Health -= Damage;
        cout << Type << " attacks " << player.name << " for " << Damage << " damage!" << endl;
        if (player.Health <= 0)
        {
            player.alive = false;
            cout << player.name << " has been defeated!" << endl;
        }
    }
*/
void Enemy::reset()
{
    Health = reset_Health;
    alive = true;
}
void Player::attack(Enemy& enemy)
{
    int totalDamage = weapon_damage;
    enemy.Health -= totalDamage;
    cout << name << " attacks " << enemy.Type << " for " << totalDamage << " damage!" << endl;
    if(enemy.Health <= 0)
    {
        enemy.alive = false;
        enemy.Health = 0; // Ensure health doesn't go negative
        cout << enemy.Type << " has been defeated!" << endl;
        enemies_defeated++;
        gainHealth();
        
            
    }
}
void Player::enemyAttack(Enemy& enemy)
{
    Health -= enemy.Damage;
    cout << enemy.Type << " attacks " << name << " for " << enemy.Damage << " damage!" << endl;
    if (Health <= 0)
    {
        alive = false;
        Health = 0; // Ensure health doesn't go negative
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
        weapon.increaseDamage(); // Increase weapon damage
        Level++;
        XP -= 100;
        cout << name << " leveled up to Level " << Level << "!" << endl;
    }
}
void Weapon::increaseDamage()
{
    Damage *= 1.5; // Increase weapon damage by 50%
}
void Player::gainHealth()
{
    Health+=10;
}
void displayPlayerStats(const Player& player)
{
    cout << left << setw(100) << " "<<"===================================="<<endl;
    cout << left << setw(100) << " "<<setw(10)<<"Player Stats:" << endl;
    cout << left << setw(100) << " "<<setw(10)<<"Name: " << player.name << endl;
    cout << left << setw(100) << " "<<setw(10)<<"Health: " << player.Health << endl;
    cout << left << setw(100) << " "<<setw(10)<<"Level: " << player.Level << endl;
    cout << left << setw(100) << " "<<setw(10)<<"Weapon Damage: " << player.weapon_damage << endl;
    cout << left << setw(100) << " "<<setw(10)<<"XP: " << player.XP << endl;
    cout << left << setw(100) << " "<<"===================================="<<endl;
}

void displayEnemyStats(Enemy& enemy)
{
    cout<<left<<setw(150)<<" "<<"===================================="<<endl;
    cout << left << setw(150) <<" " << "Enemy Stats:" << endl;
    cout << left << setw(150) << " "<<setw(10)<<"Type: " << enemy.Type << endl;
    cout << left << setw(150) << " "<<setw(10)<<"Health: " << enemy.Health << endl;
    cout << left << setw(150) << " "<<setw(10)<<"Level: " << enemy.Level << endl;
    cout << left << setw(150) << " "<<setw(10)<<"Damage: " << enemy.Damage << endl;
    cout << left << setw(150) << " "<<setw(10)<<"Strength Damage: " << enemy.strength_damage << endl;
    cout<<left<<setw(150)<<" "<<"===================================="<<endl;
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
    weapons.push_back(make_unique<Mace>());
    // Initialize enemies
    enemies.push_back(make_unique<Goblin>());
    enemies.push_back(make_unique<Orc>());
    enemies.push_back(make_unique<Zombie>());

    char play;
    cout << "Do you want to play? (y/n): ";
    
    cin >> play;
    while (play == 'y' || play == 'Y')
    {
        selectWeapon(player, weapons);

        
        Weapon weapon = *weapons[0]; // Start with the first weapon

        for (int i = 0; i < weapons.size(); ++i)
        {
            if (player.weapon_damage == weapons[i]->Damage)
            {
                weapon = *weapons[i]; // Copy the selected weapon
                cout << "You selected the " << weapon.Type << "!\n";
                break;
            }
        }

        displayPlayerStats(player);

        Enemy& enemy = *enemies[rand() % enemies.size()];
        displayEnemyStats(enemy);

        while (alive(player) && enemy.alive)
        {
            cout << "Press 'A' to attack: ";
            char choice;
            cin >> choice;

            if (choice == 'A' || choice == 'a')
            {
                player.attack(enemy);
                displayEnemyStats(enemy); // Show health after the hit

                if (!enemy.alive)
                {
                    player.gainXP(player.enemies_defeated, weapon);
                    cout << "Your current XP: " << player.XP << '\n';

                    enemy.reset(); // Restore health and alive status
                    break;
                }
            }
            else
            {
                cout << "You chose not to attack.\n";
            }

            if (enemy.alive)
            {
                player.enemyAttack(enemy);
                displayPlayerStats(player);
            }
        }
        cout << "Do you want to play again? (y/n): ";
        cin >> play;
    }

    
    return 0;
}