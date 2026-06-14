#ifndef CARD_H
#define CARD_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include "agent.h"

class Card : public QWidget {
//    Q_OBJECT

public:
    explicit Card(Agent* agent, QWidget* parent = nullptr);

    Agent* getAgent() const;
    void updateHealthDisplay();

private:
    Agent* agent;
    QLabel* nameLabel;
    QLabel* cardFrameLabel;
    QLabel* agentImageLabel;
    QLabel* healthLabel;
};

#endif // CARD_H
