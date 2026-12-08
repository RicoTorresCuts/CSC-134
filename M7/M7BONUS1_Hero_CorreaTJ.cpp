/*
 * CSC 134
 * M7BONUS - From Hero to Class
 * 12/7/26
 * 
 * This program demonstrates encapsulation using a Hero class.
 */

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

class Hero {
private:
    string name;
    int hp;
    int maxHp;

public:
    // Constructor: New heroes start with full health.
    Hero(const string& heroName, int maximumHp)
        : name(heroName),
          hp(max(0, maximumHp)),
          maxHp(max(0, maximumHp)) {
    }

    // Getter functions
    string getName() const {
        return name;
    }

    int getHp() const {
        return hp;
    }

    int getMaxHp() const {
        return maxHp;
    }

    // Reduce health without allowing it below zero.
    void takeDamage(int damage) {
        if (damage < 0) {
            return;
        }

        hp = max(0, hp - damage);
    }

    // Restore health without allowing it above maximum HP.
    void heal(int amount) {
        if (amount < 0) {
            return;
        }

        hp = min(maxHp, hp + amount);
    }
};

// Display hero information.
void displayHero(const Hero& hero) {
    cout << hero.getName()
         << " - HP: " << hero.getHp()
         << "/" << hero.getMaxHp() << endl;
}

int main() {

    // Create two heroes.
    Hero ayla("Ayla", 100);
    Hero draven("Draven", 80);

    cout << "=== HERO HEALTH TESTS ===" << endl;

    // Test 1: Damage past zero.
    cout << "\nTest 1: Damage past zero" << endl;
    ayla.takeDamage(150);
    displayHero(ayla);

    // Test 2: Healing past maximum HP.
    cout << "\nTest 2: Healing past maximum HP" << endl;
    draven.heal(50);
    displayHero(draven);

    // Test 3: Normal health changes.
    cout << "\nTest 3: Normal health changes" << endl;
    ayla.heal(40);
    draven.takeDamage(25);

    displayHero(ayla);
    displayHero(draven);

    return 0;
}

