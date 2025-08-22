#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

class Weapon {
private:
    string name;
    int damage;
    int accuracy; // percentage 0-100
public:
    Weapon(string n, int d, int a): name(n), damage(d), accuracy(a) {}
    string getName() const { return name; }
    int getDamage() const { return damage; }
    bool attemptHit() const {
        int chance = rand() % 100 + 1;
        return chance <= accuracy;
    }
};

class Character {
protected:
    string name;
    int health;
    vector<Weapon> weapons;
public:
    Character(string n): name(n), health(100) {}
    virtual void attack(Character &opponent) = 0; // pure virtual
    bool isAlive() const { return health > 0; }
    string getName() const { return name; }
    int getHealth() const { return health; }
    void reduceHealth(int dmg) { health = max(0, health - dmg); }
};

class OptimusPrime: public Character {
public:
    OptimusPrime(): Character("Optimus Prime") {
        weapons.push_back(Weapon("Ion Rifle", 6, 100));
        weapons.push_back(Weapon("Energon Swords", 12, 80));
        weapons.push_back(Weapon("Shoulder Cannon", 45, 25));
    }
    void attack(Character &opponent) override {
        Weapon weapon = weapons[rand() % weapons.size()];
        cout << name << " attacks with " << weapon.getName() << "... ";
        if (weapon.attemptHit()) {
            opponent.reduceHealth(weapon.getDamage());
            cout << "Hit! " << opponent.getName() << " health: " << opponent.getHealth() << endl;
        } else {
            cout << "Missed!" << endl;
        }
    }
};

class Megatron: public Character {
public:
    Megatron(): Character("Megatron") {
        weapons.push_back(Weapon("Fusion Cannon", 9, 90));
        weapons.push_back(Weapon("Fusion Sword", 18, 70));
        weapons.push_back(Weapon("Tank Mode", 60, 15));
    }
    void attack(Character &opponent) override {
        Weapon weapon = weapons[rand() % weapons.size()];
        cout << name << " attacks with " << weapon.getName() << "... ";
        if (weapon.attemptHit()) {
            opponent.reduceHealth(weapon.getDamage());
            cout << "Hit! " << opponent.getName() << " health: " << opponent.getHealth() << endl;
        } else {
            cout << "Missed!" << endl;
        }
    }
};

class Game {
private:
    OptimusPrime optimus;
    Megatron megatron;
public:
    void startFight() {
        cout << "=== Optimus Prime vs Megatron Fight Simulation ===" << endl;
        bool turn = true; // true: optimus, false: megatron
        while (optimus.isAlive() && megatron.isAlive()) {
            if (turn) {
                optimus.attack(megatron);
            } else {
                megatron.attack(optimus);
            }
            turn = !turn; // switch turn
        }
        cout << "\n=== Fight Over ===" << endl;
        if (optimus.isAlive())
            cout << "Winner: Optimus Prime!" << endl;
        else
            cout << "Winner: Megatron!" << endl;
        cout << "Final Health - Optimus: " << optimus.getHealth() 
             << ", Megatron: " << megatron.getHealth() << endl;
    }
};

int main() {
    srand(time(0)); // seed random
    Game g;
    g.startFight();
    return 0;
}
