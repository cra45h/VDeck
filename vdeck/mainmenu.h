#ifndef MAINMENUS_H
#define MAINMENUS_H

#include <QGraphicsScene>
#include <QGraphicsPixmapItem>
#include <QGraphicsTextItem>
#include <QGraphicsSceneMouseEvent>
#include <QPushButton>
#include <QGraphicsProxyWidget>
#include <QFont>

class MainMenu : public QGraphicsScene {
    Q_OBJECT

public:
    MainMenu(QObject* parent = nullptr);

signals:
    void playClicked();

private slots:
    void handlePlayClicked();
    void showAgentsDialog();

private:
    QGraphicsPixmapItem* backgroundItem;
    QGraphicsProxyWidget* playButtonProxy;
    QCursor customCursor;
    void onPlayClicked();
    void setupUI();
};

#endif // MAINMENUSCENE_H
