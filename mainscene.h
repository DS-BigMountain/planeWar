#ifndef MAINSCENE_H
#define MAINSCENE_H

#include <QWidget>
#include <QTimer>
#include <QKeyEvent>
#include "map.h"
#include "heroPlan.h"
#include "bullet.h"
#include "enemyplane.h"

#define ENEMY_POOL_SIZE 25

class MainScene : public QWidget
{
    Q_OBJECT

public:
    void iniScene();
    void playGame();
    void updatePosition();
    void paintEvent(QPaintEvent *);
    void mouseMoveEvent(QMouseEvent *);
    void mousePressEvent(QMouseEvent *);
    void keyPressEvent(QKeyEvent *);
    void enemyToScence();
    void enemyShoot();
    void collisionDetection();
    void resetGame();
    void playBgm();
    void stopBgm();
    void setBgmVolume(int vol);
    void playBoom();
    void drawStartScreen(QPainter &painter);
    void drawPlayingScreen(QPainter &painter);
    void drawPausedOverlay(QPainter &painter);
    void drawGameOverScreen(QPainter &painter);

    enemyPlane m_enemys[ENEMY_POOL_SIZE];
    bullet m_enemyBullets[ENEMY_BULLET_NUM];

    map m_map;
    heroPlan m_hero;
    QTimer m_Timer;
    GameState m_state;
    Difficulty m_difficulty;
    int m_score;
    int m_recorder;
    int m_spawnInterval;

    std::string m_bgmPath;
    std::string m_boomPath;
    int m_boomAlias;

    QRect m_btnEasy;
    QRect m_btnNormal;
    QRect m_btnHard;
    QRect m_btnStart;
    QRect m_btnRestart;

    MainScene(QWidget *parent = nullptr);
    ~MainScene();
};
#endif // MAINSCENE_H
