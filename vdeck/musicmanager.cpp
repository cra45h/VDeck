#include "MusicManager.h"
#include <QRandomGenerator>
#include <algorithm>

MusicManager::MusicManager(QObject* parent)
    : QObject(parent), currentIndex(0)
{
    player = new QMediaPlayer(this);
    audioOutput = new QAudioOutput(this);

    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.5); // Set your desired volume

    // Add music from resource (qrc)
    playlist.append(QUrl("qrc:/agents/s1.mp3"));
    playlist.append(QUrl("qrc:/agents/s2.mp3"));
    playlist.append(QUrl("qrc:/agents/m3.mp3"));

    shufflePlaylist();

    // When media ends, go to next
    connect(player, &QMediaPlayer::mediaStatusChanged, this, [=](QMediaPlayer::MediaStatus status) {
        if (status == QMediaPlayer::EndOfMedia) {
            playNextTrack();
        }
    });

    // Start first track
    player->setSource(playlist[currentIndex]);
    player->play();
}

void MusicManager::shufflePlaylist()
{
    std::shuffle(playlist.begin(), playlist.end(), *QRandomGenerator::global());
    currentIndex = 0;
}

void MusicManager::playNextTrack()
{
    currentIndex++;

    if (currentIndex >= playlist.size()) {
        shufflePlaylist(); // Reshuffle for next loop
    }

    player->setSource(playlist[currentIndex]);
    player->play();
}
