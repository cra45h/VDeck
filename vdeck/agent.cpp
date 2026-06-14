#include "Agent.h"
#include <QRandomGenerator>

// -------------------- Base Agent --------------------
Agent::Agent(const QString& name) : name(name), health(50) {}

QString Agent::getName() const { return name; }
int Agent::getHealth() const { return health; }
void Agent::setHealth(int value) { health = qMax(0, value); }
bool Agent::isAlive() const { return health > 0; }
void Agent::receiveDamage(int amount) { health = qMax(0, health - amount); }
void Agent::heal(int amount) {
    health += amount;
    if (health > 50) health = 50;
}

// -------------------- Phoenix --------------------
Phoenix::Phoenix() : Agent("Phoenix") {}

QString Phoenix::ability1(Agent* target) {
    int hitChance = QRandomGenerator::global()->bounded(100);
    return (hitChance < 20)
               ? name + " used Curveball! Enemy's next attack has only 10% hit chance!"
               : name + " used Curveball but it missed!";
}

QString Phoenix::ability2(Agent* target) {
    int outcome = QRandomGenerator::global()->bounded(2);
    if (outcome == 0) {
        target->receiveDamage(15);
        return name + " used Hothands and dealt 15 damage!";
    } else {
        heal(15);
        return name + " used Hothands and healed 15 HP!";
    }
}

QString Phoenix::ability3(Agent* target) {
    int chance = QRandomGenerator::global()->bounded(100);
    if (chance < 50)
        return name + " used Blaze and might dodge the next attack!";
    else if (chance < 60) {
        heal(10);
        return name + " used Blaze and healed 10 HP!";
    }
    return name + " used Blaze!";
}

QString Phoenix::getAbilityName(int index) const {
    switch (index) {
    case 0: return "Curveball";
    case 1: return "Hothands";
    case 2: return "Blaze";
    default: return "Unknown";
    }
}

// -------------------- Sage --------------------
Sage::Sage() : Agent("Sage") {}

QString Sage::ability1(Agent* target) {
    int damage = QRandomGenerator::global()->bounded(10, 21);
    target->receiveDamage(damage);
    return name + " used Sloworb and dealt " + QString::number(damage) + " damage!";
}

QString Sage::ability2(Agent* target) {
    heal(15);
    return name + " used Healingorb and restored 15 HP!";
}

QString Sage::ability3(Agent* target) {
    int chance = QRandomGenerator::global()->bounded(100);
    if (chance < 50) {
        target->receiveDamage(10);
        return name + " used Barrier! Reflected damage to enemy!";
    }
    return name + " used Barrier! Next attack will be blocked!";
}

QString Sage::getAbilityName(int index) const {
    switch (index) {
    case 0: return "Sloworb";
    case 1: return "Healingorb";
    case 2: return "Barrier";
    default: return "Unknown";
    }
}

// -------------------- Viper --------------------
Viper::Viper() : Agent("Viper") {}

QString Viper::ability1(Agent* target) {
    target->receiveDamage(15);
    return name + " used Snake Bite and dealt 15 damage!";
}

QString Viper::ability2(Agent* target) {
    int chance = QRandomGenerator::global()->bounded(100);
    if (chance < 50) {
        target->receiveDamage(10);
        return name + " used Toxic Screen and dealt 10 damage!";
    }
    return name + " used Toxic Screen! May reflect next attack!";
}

QString Viper::ability3(Agent* target) {
    target->receiveDamage(20);
    return name + " used Poison Cloud! Enemy will suffer HP decay (20 damage)!";
}

QString Viper::getAbilityName(int index) const {
    switch (index) {
    case 0: return "Snake Bite";
    case 1: return "Toxic Screen";
    case 2: return "Poison Cloud";
    default: return "Unknown";
    }
}

// -------------------- Raze --------------------
Raze::Raze() : Agent("Raze") {}

QString Raze::ability1(Agent* target) {
    target->receiveDamage(25);
    return name + " used Showstopper and dealt 25 damage!";
}

QString Raze::ability2(Agent* target) {
    int damage = QRandomGenerator::global()->bounded(5, 21);
    target->receiveDamage(damage);
    return name + " used Paintshells and dealt " + QString::number(damage) + " damage!";
}

QString Raze::ability3(Agent* target) {
    int damage = QRandomGenerator::global()->bounded(0, 16);
    target->receiveDamage(damage);
    return name + " used Boombot and dealt " + QString::number(damage) + " damage!";
}

QString Raze::getAbilityName(int index) const {
    switch (index) {
    case 0: return "Showstopper";
    case 1: return "Paintshells";
    case 2: return "Boombot";
    default: return "Unknown";
    }
}

// -------------------- Kayo --------------------
Kayo::Kayo() : Agent("Kayo") {}

QString Kayo::ability1(Agent* target) {
    target->receiveDamage(5);
    int chance = QRandomGenerator::global()->bounded(100);
    if (chance < 10)
        return name + " used Flash and enemy might miss next attack!";
    return name + " used Flash and dealt 5 damage!";
}

QString Kayo::ability2(Agent* target) {
    int chance = QRandomGenerator::global()->bounded(100);
    if (chance < 50)
        return name + " used Zeropoint! Enemy might deal no damage next round!";
    return name + " used Zeropoint!";
}

QString Kayo::ability3(Agent* target) {
    target->receiveDamage(20);
    return name + " used Fragment and dealt 20 damage!";
}

QString Kayo::getAbilityName(int index) const {
    switch (index) {
    case 0: return "Flash";
    case 1: return "Zeropoint";
    case 2: return "Fragment";
    default: return "Unknown";
    }
}

// -------------------- Killjoy --------------------
Killjoy::Killjoy() : Agent("Killjoy") {}

QString Killjoy::ability1(Agent* target) {
    target->receiveDamage(15);
    return name + " used Nanoswarm and dealt 15 damage!";
}

QString Killjoy::ability2(Agent* target) {
    int damage = QRandomGenerator::global()->bounded(0, 21);
    target->receiveDamage(damage);
    return name + " used Turret and dealt " + QString::number(damage) + " damage!";
}

QString Killjoy::ability3(Agent* target) {
    int chance = QRandomGenerator::global()->bounded(100);
    if (chance < 75)
        return name + " used Lockdown! Enemy may not deal damage next round!";
    return name + " used Lockdown!";
}

QString Killjoy::getAbilityName(int index) const {
    switch (index) {
    case 0: return "Nanoswarm";
    case 1: return "Turret";
    case 2: return "Lockdown";
    default: return "Unknown";
    }
}

// -------------------- Breach --------------------
Breach::Breach() : Agent("Breach") {}

QString Breach::ability1(Agent* target) {
    target->receiveDamage(5);
    int chance = QRandomGenerator::global()->bounded(100);
    if (chance < 10)
        return name + " used Flashpoint! Enemy might miss next turn!";
    return name + " used Flashpoint and dealt 5 damage!";
}

QString Breach::ability2(Agent* target) {
    int damage = QRandomGenerator::global()->bounded(10, 21);
    target->receiveDamage(damage);
    return name + " used Aftershock and dealt " + QString::number(damage) + " damage!";
}

QString Breach::ability3(Agent* target) {
    int chance = QRandomGenerator::global()->bounded(100);
    target->receiveDamage(5);
    if (chance < 50)
        return name + " used Faultline! Enemy might miss next attack!";
    return name + " used Faultline and dealt 5 damage!";
}

QString Breach::getAbilityName(int index) const {
    switch (index) {
    case 0: return "Flashpoint";
    case 1: return "Aftershock";
    case 2: return "Faultline";
    default: return "Unknown";
    }
}
