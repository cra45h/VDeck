#include "GameScreen.h"
#include <QPixmap>
#include <QDebug>
#include <QFont>
#include <QFontMetrics>
#include <QMessageBox>

GameScreen::GameScreen(Agent* agent1, Agent* agent2, QWidget* parent)
    : QWidget(parent), player1(agent1), player2(agent2) {

    setFixedSize(960, 540);

    turnQueue.enqueue(player1);
    turnQueue.enqueue(player2);
    currentTurnAgent = turnQueue.head();

    setupUI();
    updateUI();
}

void GameScreen::setupUI() {
    // Background
    backgroundLabel = new QLabel(this);
    backgroundLabel->setPixmap(QPixmap(":/agents/background.png").scaled(size(), Qt::KeepAspectRatioByExpanding));
    backgroundLabel->setGeometry(0, 0, width(), height());
    backgroundLabel->lower();

    // Dialogue Box
    dialogueBox = new QLabel(this);
    dialogueBox->setText("Battle started!");
    dialogueBox->setWordWrap(true);
    dialogueBox->setAlignment(Qt::AlignJustify | Qt::AlignVCenter);
    dialogueBox->setStyleSheet(R"(
        QLabel {
            background-color: transparent;
            border-radius: 10px;
            border: 2.5px solid #FFD700;
            background-image: url(:/agents/button.png);
            background-repeat: no-repeat;
            background-position: center;
            color: #FFD700;
            padding: 10px;
        }
    )");
    dialogueBox->setGeometry(20, 20, 350, 100);

    // Cards
    player1Card = new Card(player1, this);
    player2Card = new Card(player2, this);
    player1Card->move(20, height() - player1Card->height() - 10);
    player2Card->move(width() - player2Card->width() - 20, 80);

    // Ability Buttons
    QString buttonStyle = R"(
        QPushButton {
            background-color: transparent;
            border-radius: 10px;
            border: 2.5px solid #FFD700;
            background-image: url(:/agents/button.png);
            background-repeat: no-repeat;
            background-position: center;
            color: #FFD700;
        }
        QPushButton:hover {
            background-color: rgba(0, 0, 0, 0.3);
            border-color: #FFA500;
            color: #FFA000;
        }
    )";

    abilityButton1 = new QPushButton(player1->getAbilityName(0), this);
    abilityButton2 = new QPushButton(player1->getAbilityName(1), this);
    abilityButton3 = new QPushButton(player1->getAbilityName(2), this);

    QList<QPushButton*> buttons = {abilityButton1, abilityButton2, abilityButton3};
    int startX = 50;
    int startY = height() - 60;

    for (int i = 0; i < buttons.size(); ++i) {
        buttons[i]->setGeometry(startX + i * 170, startY, 160, 40);
        buttons[i]->setStyleSheet(buttonStyle);
    }

    connect(abilityButton1, &QPushButton::clicked, this, &GameScreen::onAbility1Clicked);
    connect(abilityButton2, &QPushButton::clicked, this, &GameScreen::onAbility2Clicked);
    connect(abilityButton3, &QPushButton::clicked, this, &GameScreen::onAbility3Clicked);
}

void GameScreen::updateUI() {
    player1Card->update();
    player2Card->update();

    currentTurnAgent = turnQueue.head();
 //   bool isPlayerTurn = (currentTurnAgent == player1);

    abilityButton1->setText(currentTurnAgent->getAbilityName(0));
    abilityButton2->setText(currentTurnAgent->getAbilityName(1));
    abilityButton3->setText(currentTurnAgent->getAbilityName(2));

    // Enable buttons for current turn (whether player1 or player2)
    abilityButton1->setEnabled(true);
    abilityButton2->setEnabled(true);
    abilityButton3->setEnabled(true);
}

void GameScreen::displayDialogue(const QString& text) {
    dialogueBox->setText(text);
}

void GameScreen::endTurn() {
    Agent* finished = turnQueue.dequeue();
    turnQueue.enqueue(finished);
    currentTurnAgent = turnQueue.head();
    player1Card->updateHealthDisplay();
    player2Card->updateHealthDisplay();
    updateUI();
    checkEndGame();
}

void GameScreen::onAbility1Clicked() {
    Agent* attacker = currentTurnAgent;
    Agent* target = (attacker == player1) ? player2 : player1;

    QString result = attacker->ability1(target);
    displayDialogue(result);
    endTurn();
}

void GameScreen::onAbility2Clicked() {
    Agent* attacker = currentTurnAgent;
    Agent* target = (attacker == player1) ? player2 : player1;

    QString result = attacker->ability2(target);
    displayDialogue(result);
    endTurn();
}

void GameScreen::onAbility3Clicked() {
    Agent* attacker = currentTurnAgent;
    Agent* target = (attacker == player1) ? player2 : player1;

    QString result = attacker->ability3(target);
    displayDialogue(result);
    endTurn();
}

void GameScreen::checkEndGame() {
    if (player1->getHealth() <= 0 || player2->getHealth() <= 0) {
        QString winner = (player1->getHealth() > 0) ? player1->getName() : player2->getName();
        QMessageBox::information(this, "Game Over", winner + " wins!");
        abilityButton1->setEnabled(false);
        abilityButton2->setEnabled(false);
        abilityButton3->setEnabled(false);
        displayDialogue("Game Over! " + winner + " wins!");
    }
}
