#include "mainwindow.h"
#include <QGraphicsView>
#include "mainmenu.h"
#include "musicmanager.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    QGraphicsView* view = new QGraphicsView(this);
    menu = new MainMenu();
    agentSelect = new AgentSelect(this);
    view->setScene(menu);
    agentSelect = new AgentSelect(this);
    setCentralWidget(view);
    MusicManager* bgm = new MusicManager(this);
    connect(agentSelect, &AgentSelect::agentsSelected, this, &MainWindow::onAgentsSelected);
    connect(menu, &MainMenu::playClicked, this, &MainWindow::showAgentSelect);

}
void MainWindow::showAgentSelect() {
    setCentralWidget(agentSelect);  // QWidget-based AgentSelect
}
void MainWindow::onAgentsSelected(Agent* player1, Agent* player2) {
    gameScreen = new GameScreen(player1, player2, this);
    setCentralWidget(gameScreen);
}
