#ifndef MUSICMANAGER_H
#define MUSICMANAGER_H

#include <QObject>
#include <QMediaPlayer>
#include <QAudioOutput>
#include <QVector>
#include <QUrl>

class MusicManager : public QObject
{
    Q_OBJECT

public:
    explicit MusicManager(QObject* parent = nullptr);

private slots:
    void playNextTrack();

private:
    QMediaPlayer* player;
    QAudioOutput* audioOutput;
    QVector<QUrl> playlist;
    int currentIndex;

    void shufflePlaylist();
};

#endif // MUSICMANAGER_H
