#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "mainmenu.h"
#include "agentselect.h"
#include "gamescreen.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void showAgentSelect();
    void onAgentsSelected(Agent* player1, Agent* player2);

private:
    MainMenu* menu;
    AgentSelect* agentSelect;
    GameScreen* gameScreen;
};

#endif // MAINWINDOW_H
