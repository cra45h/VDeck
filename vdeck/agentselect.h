#ifndef AGENTSELECT_H
#define AGENTSELECT_H

#include <QWidget>
#include <QListView>
#include <QLabel>
#include <QPushButton>
#include <QStandardItemModel>
#include "card.h"

class AgentSelect : public QWidget {
    Q_OBJECT

public:
    explicit AgentSelect(QWidget* parent = nullptr);

signals:
    void agentsSelected(Agent* player1, Agent* player2);

private slots:
    void onAgentThumbnailClicked(const QModelIndex& index);
    void onSelectButtonClicked();

private:
    void setupUI();
    void loadAgents();
    void updateCardPreview(Agent* agent);

    QListView* thumbnailListView;     // Left side - agent PNGs
    QListView* cardDisplayView;       // Right side - displays card
    QStandardItemModel* thumbnailModel;

    Card* currentCard;
    QPushButton* selectButton;
    QLabel* statusLabel;

    QList<Agent*> agentList;
    Agent* selectedAgent1;
    Agent* selectedAgent2;
    int selectionStage; // 1 = selecting player1, 2 = selecting player2
};

#endif // AGENTSELECT_H
