#include "player.hpp"
#include "flacfile.h"
#include "ui_player.h"
#include <QResizeEvent>
#include <QTimer>
#include <qfileinfo.h>
#include <taglib/tpropertymap.h>

Player::Player(QWidget* parent, MusicPlayer* musicPlayer)
  : QWidget(parent)
  , ui(new Ui::Player) {
    ui->setupUi(this);

    connect(musicPlayer, &MusicPlayer::songChanged, this, [this](const Song* song) {
        currentSong = song;
        rebuild();
    });
}

void Player::rebuild() {
    if (currentSong == nullptr) {
        ui->artist->hide();
        ui->cover->hide();
        ui->lyrics->hide();
        ui->title->setText("No song playing!");
        return;
    }

    TagLib::FLAC::File file(currentSong->filePath.toUtf8().constData());
    TagLib::Tag* tag = file.tag();

    QImage albumArt; // maybe save art in song info to avoid getting it every time
    auto pictures = file.pictureList();
    if (!pictures.isEmpty()) {
        const auto* picture = pictures.front();
        QByteArray albumArtData(picture->data().data(), picture->data().size());
        albumArt.loadFromData(albumArtData);
    }

    if (!albumArt.isNull()) {
        ui->cover->setPixmap(
          QPixmap::fromImage(albumArt).scaled(
            ui->cover->size(),
            Qt::KeepAspectRatio,
            Qt::SmoothTransformation));
    } else {
        ui->cover->setText("Cover");
    }

    ui->title->setText(currentSong->songInfo.title);
    ui->artist->setText(currentSong->songInfo.artist);
    ui->title->show();
    ui->artist->show();

    auto lyrics = file.properties()["UNSYNCEDLYRICS"];
    if (!lyrics.isEmpty()) {
        ui->lyrics->setText(QString::fromStdString(lyrics.front().to8Bit(true)));
        ui->lyrics->show();
    } else {
        ui->lyrics->hide();
    }
}

void Player::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    QTimer::singleShot(0, this, [this]() { rebuild(); });
}

Player::~Player() { delete ui; }
