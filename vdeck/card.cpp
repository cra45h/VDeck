#include "card.h"
#include <QMouseEvent>
#include <QPixmap>
#include <QFile>
#include <QStackedLayout>
#include <QHBoxLayout>

Card::Card(Agent* agent, QWidget* parent)
    : QWidget(parent), agent(agent)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(5);


    agentImageLabel = new QLabel(this);
    QString agentImgPath = ":/agents/" + agent->getName().toLower() + ".png";
    if (QFile::exists(agentImgPath))
        agentImageLabel->setPixmap(QPixmap(agentImgPath).scaled(150, 150, Qt::KeepAspectRatio));
    else
        agentImageLabel->setText("[Image]");
    agentImageLabel->setFixedSize(500, 350);
    agentImageLabel->setAlignment(Qt::AlignCenter);
    agentImageLabel->setAttribute(Qt::WA_TransparentForMouseEvents);

    // Card frame
    cardFrameLabel = new QLabel(this);
    QPixmap framePixmap(":/agents/card.png");
    cardFrameLabel->setPixmap(framePixmap.scaled(250, 250, Qt::KeepAspectRatio));
    cardFrameLabel->setFixedSize(500, 350);
    cardFrameLabel->setAlignment(Qt::AlignCenter);
    nameLabel = new QLabel(agent->getName(), this);
    nameLabel->setAlignment(Qt::AlignCenter);
    nameLabel->setFixedSize(500, 190);
    nameLabel->setStyleSheet("color: white; font-weight: bold;");
    // Agent image overlay
    healthLabel = new QLabel("HP: " + QString::number(agent->getHealth()), this);
    healthLabel->setAlignment(Qt::AlignCenter);
    healthLabel->setStyleSheet("color: green;");
    healthLabel->setFixedSize(500,507);

    setStyleSheet(R"(
        QWidget {
            background-color: transparent;
        }
    )");
    setFixedSize(480, 450);
}

Agent* Card::getAgent() const {
    return agent;
}

void Card::updateHealthDisplay() {
    healthLabel->setText("HP: " + QString::number(agent->getHealth()));
}

