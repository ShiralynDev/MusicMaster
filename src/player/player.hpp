#pragma once

#include "../musicUtils/musicFinder/musicFinder.hpp"
#include "src/musicUtils/musicPlayer/musicPlayer.hpp"
#include <QWidget>

namespace Ui {
    class Player;
}

class Player : public QWidget {
    Q_OBJECT

public:
    explicit Player(QWidget* parent = nullptr, MusicPlayer* musicPlayer = nullptr);
    void rebuild();
    ~Player();

signals:

protected:
    void resizeEvent(QResizeEvent* event) override;

private:
    Ui::Player* ui;
    MusicPlayer* musicPlayer;

    const Song* currentSong = nullptr;
};
