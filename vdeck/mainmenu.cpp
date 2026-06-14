#include "MainMenu.h"
#include <QGraphicsView>
#include <QPushButton>
#include <QApplication>
#include <QFontDatabase>
#include <QGraphicsProxyWidget>
#include <QGraphicsTextItem>
#include <QDebug>
#include <QLabel>
#include <QGridLayout>
#include <QDialog>
#include <QScrollArea>

MainMenu::MainMenu(QObject* parent)
    : QGraphicsScene(parent)
{
    setupUI();
}

void MainMenu::setupUI() {
    // Set scene size
    setSceneRect(0, 0, 960, 540); // 16:9 resolution

    // Load background
    QPixmap bg(":/agents/mainmenu.png");
    backgroundItem = addPixmap(bg.scaled(sceneRect().size().toSize()));
    backgroundItem->setZValue(-1);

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
    //Play Button
    QPushButton* playButton = new QPushButton("PLAY");
    playButton->setStyleSheet(buttonStyle);
    playButton->setFixedSize(200, 60); // match your button.png size
    connect(playButton, &QPushButton::clicked, this, &MainMenu::playClicked);
    QGraphicsProxyWidget* playProxy = addWidget(playButton);
    playProxy->setPos(sceneRect().width() / 2 - 100, sceneRect().height() / 2 - 100);
    // AGENTS Button
    QPushButton* agentsButton = new QPushButton("AGENTS");
    agentsButton->setStyleSheet(buttonStyle);
    agentsButton->setFixedSize(200, 60);
    QGraphicsProxyWidget* agentsProxy = addWidget(agentsButton);
    connect(agentsButton, &QPushButton::clicked, this, &MainMenu::showAgentsDialog);
    agentsProxy->setPos(sceneRect().width() / 2 - 100, sceneRect().height() / 2 - 20);
    //Exit Button
    QPushButton* exitButton = new QPushButton("EXIT");
    exitButton->setStyleSheet(buttonStyle);
    exitButton->setFixedSize(200, 60);
    connect(exitButton, &QPushButton::clicked, qApp, &QApplication::quit);
    QGraphicsProxyWidget* exitProxy = addWidget(exitButton);
    exitProxy->setPos(sceneRect().width() / 2 - 100, sceneRect().height() / 2 + 60);

    // --- Custom Cursor ---
    QPixmap cursorPixmap(":/agents/cursor.png");
    QCursor customCursor(cursorPixmap.scaled(40, 40));
    QApplication::setOverrideCursor(customCursor);
}
void MainMenu::handlePlayClicked() {
    emit playClicked();
}
void MainMenu::onPlayClicked() {
    qDebug() << "Play button clicked!";
    // You can emit a custom signal here to change scene
}
void MainMenu::showAgentsDialog() {
    QDialog* dialog = new QDialog();
    dialog->setWindowTitle("Agents");
    dialog->setFixedSize(960, 540);


    QScrollArea* scrollArea = new QScrollArea(dialog);
    scrollArea->setWidgetResizable(true);
    QWidget* container = new QWidget();
    QGridLayout* layout = new QGridLayout(container);

    QStringList agentNames = {
        "Viper","Kayo", "Phoenix", "Sage", "Killjoy", "Raze", "Breach"
        // Add more if needed
    };

    int row = 0, col = 0;
    for (const QString& name : agentNames) {
        QVBoxLayout* cardLayout = new QVBoxLayout();
        QLabel* image = new QLabel();
        image->setPixmap(QPixmap(":/agents/" + name.toLower() + ".png").scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));
        image->setAlignment(Qt::AlignCenter);

        QLabel* label = new QLabel(name);
        label->setAlignment(Qt::AlignCenter);
        label->setStyleSheet("color: white; font-weight: bold;");
        cardLayout->addWidget(image);
        cardLayout->addWidget(label);

        QWidget* card = new QWidget();
        card->setLayout(cardLayout);
        layout->addWidget(card, row, col);

        col++;
        if (col >= 3) { col = 0; row++; }
    }

    container->setLayout(layout);
    scrollArea->setWidget(container);

    QVBoxLayout* mainLayout = new QVBoxLayout(dialog);
    mainLayout->addWidget(scrollArea);
    dialog->setLayout(mainLayout);
    dialog->exec();
}
