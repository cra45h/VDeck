#include "agentselect.h"
#include "agent.h"  // Make sure this includes all subclasses: Phoenix, Sage, etc.
#include <QStandardItem>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPixmap>
#include <QDebug>

AgentSelect::AgentSelect(QWidget* parent)
    : QWidget(parent),
    thumbnailListView(new QListView(this)),
    cardDisplayView(new QListView(this)),
    thumbnailModel(new QStandardItemModel(this)),
    currentCard(nullptr),
    selectButton(new QPushButton("Select Agent 1", this)),
    statusLabel(new QLabel("Select Agent 1", this)),
    selectedAgent1(nullptr),
    selectedAgent2(nullptr),
    selectionStage(1)
{
    setupUI();
    loadAgents();
}

void AgentSelect::setupUI() {
    // Layouts
    QHBoxLayout* mainLayout = new QHBoxLayout(this);
    QVBoxLayout* leftLayout = new QVBoxLayout();
    QVBoxLayout* rightLayout = new QVBoxLayout();

    // Thumbnail list
    thumbnailListView->setModel(thumbnailModel);
    thumbnailListView->setFixedWidth(400);
    thumbnailListView->setSpacing(10);
    thumbnailListView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    thumbnailListView->setSelectionMode(QAbstractItemView::SingleSelection);
    connect(thumbnailListView, &QListView::clicked, this, &AgentSelect::onAgentThumbnailClicked);

    // Card display view
    cardDisplayView->setFixedSize(500, 300);
    cardDisplayView->setEditTriggers(QAbstractItemView::NoEditTriggers);
    cardDisplayView->setSelectionMode(QAbstractItemView::NoSelection);

    // Select button
    QString buttonStyle = R"(
        QPushButton {
            background-color: transparent;
            border-radius: 10px;
            border-color: yellow;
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
    selectButton->setEnabled(false);
    selectButton->setStyleSheet(buttonStyle);
    connect(selectButton, &QPushButton::clicked, this, &AgentSelect::onSelectButtonClicked);

    // Status label
    statusLabel->setStyleSheet("color: white; font-weight: bold;");
    statusLabel->setAlignment(Qt::AlignCenter);

    leftLayout->addWidget(thumbnailListView);
    rightLayout->addWidget(cardDisplayView);
    rightLayout->addWidget(statusLabel);
    rightLayout->addWidget(selectButton);

    mainLayout->addLayout(leftLayout);
    mainLayout->addLayout(rightLayout);

    setLayout(mainLayout);
    setStyleSheet("background-color: #202020;");
}

void AgentSelect::loadAgents() {
    agentList.append(new Phoenix());
    agentList.append(new Sage());
    agentList.append(new Viper());
    agentList.append(new Raze());
    agentList.append(new Kayo());
    agentList.append(new Killjoy());
    agentList.append(new Breach());

    for (Agent* agent : agentList) {
        QString imgPath = ":/agents/" + agent->getName().toLower() + ".png";
        QStandardItem* item = new QStandardItem();
        item->setData(QPixmap(imgPath).scaled(80, 80, Qt::KeepAspectRatio), Qt::DecorationRole);
        item->setData(agent->getName(), Qt::DisplayRole);
        thumbnailModel->appendRow(item);
    }
}

void AgentSelect::onAgentThumbnailClicked(const QModelIndex& index) {
    int row = index.row();
    if (row >= 0 && row < agentList.size()) {
        Agent* selected = agentList[row];
        updateCardPreview(selected);
        selectButton->setEnabled(true);
    }
}

void AgentSelect::updateCardPreview(Agent* agent) {
    if (currentCard) {
        delete currentCard;
        currentCard = nullptr;
    }

    currentCard = new Card(agent);
    cardDisplayView->setModel(nullptr);
    QStandardItemModel* model = new QStandardItemModel(cardDisplayView);
    QStandardItem* item = new QStandardItem();
    item->setSizeHint(currentCard->size());
    model->appendRow(item);
    cardDisplayView->setModel(model);
    cardDisplayView->setIndexWidget(model->index(0, 0), currentCard);
}

void AgentSelect::onSelectButtonClicked() {
    if (!currentCard) return;

    if (selectionStage == 1) {
        selectedAgent1 = currentCard->getAgent();
        statusLabel->setText("Select Agent 2");
        selectButton->setText("Select Agent 2");
        selectionStage = 2;
        selectButton->setEnabled(false);
        currentCard = nullptr;
        cardDisplayView->setModel(nullptr);
    } else if (selectionStage == 2) {
        selectedAgent2 = currentCard->getAgent();
        emit agentsSelected(selectedAgent1, selectedAgent2);
        this->hide();  // Hide the widget after selection
    }
}
