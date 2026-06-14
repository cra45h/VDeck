#ifndef AGENT_H
#define AGENT_H

#include <QString>
#include <QRandomGenerator>

class Agent {
protected:
    QString name;
    int health;

public:
    Agent(const QString& name);

    virtual ~Agent() {}

    QString getName() const;
    int getHealth() const;
    void setHealth(int value);
    bool isAlive() const;
    void receiveDamage(int amount);
    void heal(int amount);
    virtual QString getAbilityName(int index) const = 0; // Pure virtual function
    virtual QString ability1(Agent* target) = 0;
    virtual QString ability2(Agent* target) = 0;
    virtual QString ability3(Agent* target) = 0;
};

class Phoenix : public Agent {
public:
    Phoenix();
    QString ability1(Agent* target) override; // Curveball
    QString ability2(Agent* target) override; // Hothands
    QString ability3(Agent* target) override; // Blaze
    QString getAbilityName(int index) const override;
};

class Sage : public Agent {
public:
    Sage();
    QString ability1(Agent* target) override; // Sloworb
    QString ability2(Agent* target) override; // Healingorb
    QString ability3(Agent* target) override; // Barrier
    QString getAbilityName(int index) const override;
};

class Viper : public Agent {
public:
    Viper();
    QString ability1(Agent* target) override; // Snake Bite
    QString ability2(Agent* target) override; // Toxic Screen
    QString ability3(Agent* target) override; // Poison Cloud
    QString getAbilityName(int index) const override;
};

class Raze : public Agent {
public:
    Raze();
    QString ability1(Agent* target) override; // Showstopper
    QString ability2(Agent* target) override; // Paintshells
    QString ability3(Agent* target) override; // Boombot
    QString getAbilityName(int index) const override;
};

class Kayo : public Agent {
public:
    Kayo();
    QString ability1(Agent* target) override; // Flash
    QString ability2(Agent* target) override; // Zeropoint
    QString ability3(Agent* target) override; // Fragment
    QString getAbilityName(int index) const override;
};

class Killjoy : public Agent {
public:
    Killjoy();
    QString ability1(Agent* target) override; // Nanoswarm
    QString ability2(Agent* target) override; // Turret
    QString ability3(Agent* target) override; // Lockdown
    QString getAbilityName(int index) const override;
};

class Breach : public Agent {
public:
    Breach();
    QString ability1(Agent* target) override; // Flashpoint
    QString ability2(Agent* target) override; // Aftershock
    QString ability3(Agent* target) override; // Faultline
    QString getAbilityName(int index) const override;
};

#endif // AGENT_H
