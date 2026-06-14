#ifndef GAMESCREEN_H
#define GAMESCREEN_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QQueue>
#include "Agent.h"
#include "Card.h"

class GameScreen : public QWidget {
    Q_OBJECT

public:
    GameScreen(Agent* agent1, Agent* agent2, QWidget* parent = nullptr);

private slots:
    void onAbility1Clicked();
    void onAbility2Clicked();
    void onAbility3Clicked();
signals:
    void returnToMainMenu();

private:
    Agent* player1;
    Agent* player2;
    Agent* currentTurnAgent;

    QLabel* backgroundLabel;
    QLabel* dialogueBox;
    Card* player1Card;
    Card* player2Card;
    QPushButton* abilityButton1;
    QPushButton* abilityButton2;
    QPushButton* abilityButton3;

    QQueue<Agent*> turnQueue;

    void setupUI();
    void updateUI();
    void displayDialogue(const QString& text);
    void endTurn();
    void checkEndGame();
};

#endif // GAMESCREEN_H
