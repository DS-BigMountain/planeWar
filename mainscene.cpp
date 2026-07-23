#include "mainscene.h"
#include "config.h"
#include <QPainter>
#include <QMouseEvent>
#include <QKeyEvent>
#include <QCoreApplication>
#include <QDir>
#include <ctime>
#include <windows.h>
#pragma comment(lib, "winmm.lib")

MainScene::MainScene(QWidget *parent)
    : QWidget(parent)
{
    iniScene();
    playGame();
}

static std::string resPath(const std::string &filename)
{
    QString base = QCoreApplication::applicationDirPath();
    QStringList tries = {
        base + "/res/" + QString::fromStdString(filename),
        base + "/../res/" + QString::fromStdString(filename),
        base + "/../../res/" + QString::fromStdString(filename),
        base + "/../../../res/" + QString::fromStdString(filename),
    };
    for (const auto &p : tries)
    {
        if (QFile::exists(p))
            return QDir::toNativeSeparators(QFileInfo(p).absoluteFilePath()).toStdString();
    }
    return QDir::toNativeSeparators(QFileInfo(base + "/res/" + QString::fromStdString(filename))
                                        .absoluteFilePath()).toStdString();
}

static void mci(const std::string &cmd)
{
    mciSendStringA(cmd.c_str(), nullptr, 0, nullptr);
}

void MainScene::iniScene()
{
    setFixedSize(GAME_WIDTH, GAME_HEIGHT);
    setWindowTitle(GAME_TITLE);
    setWindowIcon(QIcon(GAME_ICON));
    setMouseTracking(true);

    m_Timer.setInterval(GAME_RATE);
    m_recorder = 0;
    m_state = START;
    m_difficulty = NORMAL;
    m_score = 0;
    m_spawnInterval = DIFF_PARAMS[NORMAL].spawnInterval;
    m_boomAlias = 0;
    srand((unsigned int)time(NULL));

    m_bgmPath = resPath("bgm.mp3");
    m_boomPath = resPath("boom.mp3");

    for (int i = 0; i < ENEMY_BULLET_NUM; i++)
    {
        m_enemyBullets[i].m_Bullet.load(ENEMY_BULLET_PATH);
        m_enemyBullets[i].m_direction = 1;
        m_enemyBullets[i].m_Speed = ENEMY_BULLET_SPEED;
        m_enemyBullets[i].m_Rect.setWidth(m_enemyBullets[i].m_Bullet.width());
        m_enemyBullets[i].m_Rect.setHeight(m_enemyBullets[i].m_Bullet.height());
    }

    m_btnEasy      = QRect(90,  420, 120, 40);
    m_btnNormal    = QRect(240, 420, 120, 40);
    m_btnHard      = QRect(390, 420, 120, 40);
    m_btnStart     = QRect(200, 500, 200, 50);
    m_btnRestart   = QRect(200, 520, 200, 50);
}

void MainScene::playBgm()
{
    mci("close bgm");
    std::string cmd = "open \"" + m_bgmPath + "\" type mpegvideo alias bgm";
    mci(cmd);
    mci("play bgm repeat");
}

void MainScene::stopBgm()
{
    mci("stop bgm");
    mci("close bgm");
}

void MainScene::setBgmVolume(int vol)
{
    char buf[64];
    snprintf(buf, sizeof(buf), "setaudio bgm volume to %d", vol);
    mci(buf);
}

void MainScene::playBoom()
{
    m_boomAlias++;
    char alias[32];
    snprintf(alias, sizeof(alias), "boom%d", m_boomAlias);
    std::string openCmd = "open \"" + m_boomPath + "\" type mpegvideo alias " + alias;
    mci(openCmd);
    std::string playCmd = std::string("play ") + alias;
    mci(playCmd);
}

void MainScene::playGame()
{
    connect(&m_Timer, &QTimer::timeout, [=]() {
        if (m_state != PLAYING)
            return;

        enemyToScence();
        enemyShoot();
        updatePosition();
        update();
        collisionDetection();
    });
}

void MainScene::updatePosition()
{
    m_map.mapPosition();
    m_hero.shoot();

    if (m_hero.m_invincible > 0)
        m_hero.m_invincible--;

    for (int i = 0; i < BULLET_NUM; i++)
    {
        if (!m_hero.m_bullets[i].m_Free)
            m_hero.m_bullets[i].updatePosition();
    }

    for (int i = 0; i < ENEMY_BULLET_NUM; i++)
    {
        if (!m_enemyBullets[i].m_Free)
            m_enemyBullets[i].updatePosition();
    }

    for (int i = 0; i < ENEMY_POOL_SIZE; i++)
    {
        if (!m_enemys[i].m_Free)
            m_enemys[i].updatePosition();
    }
}

void MainScene::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    switch (m_state)
    {
    case START:    drawStartScreen(painter);    break;
    case PLAYING:  drawPlayingScreen(painter);  break;
    case PAUSED:   drawPlayingScreen(painter);
                   drawPausedOverlay(painter);  break;
    case GAMEOVER: drawPlayingScreen(painter);
                   drawGameOverScreen(painter); break;
    }
}

void MainScene::drawStartScreen(QPainter &painter)
{
    painter.drawPixmap(0, 0, m_map.m_map2);
    painter.fillRect(0, 0, GAME_WIDTH, GAME_HEIGHT, QColor(0, 0, 0, 160));

    QFont titleFont("Microsoft YaHei", 36, QFont::Bold);
    painter.setFont(titleFont);
    painter.setPen(Qt::white);
    painter.drawText(QRect(0, 200, GAME_WIDTH, 60), Qt::AlignCenter, "飞机大战");

    QFont versionFont("Microsoft YaHei", 14);
    painter.setFont(versionFont);
    painter.setPen(QColor(200, 200, 200));
    painter.drawText(QRect(0, 265, GAME_WIDTH, 30), Qt::AlignCenter, "v1.2");

    QFont btnFont("Microsoft YaHei", 16);
    painter.setFont(btnFont);

    {
        bool sel = (m_difficulty == EASY);
        painter.setPen(sel ? QColor(255, 215, 0) : QColor(180, 180, 180));
        painter.setBrush(sel ? QColor(255, 215, 0, 60) : Qt::NoBrush);
        painter.drawRoundedRect(m_btnEasy, 8, 8);
        painter.setPen(sel ? QColor(255, 215, 0) : Qt::white);
        painter.setBrush(Qt::NoBrush);
        painter.drawText(m_btnEasy, Qt::AlignCenter, "简单");
    }
    {
        bool sel = (m_difficulty == NORMAL);
        painter.setPen(sel ? QColor(255, 215, 0) : QColor(180, 180, 180));
        painter.setBrush(sel ? QColor(255, 215, 0, 60) : Qt::NoBrush);
        painter.drawRoundedRect(m_btnNormal, 8, 8);
        painter.setPen(sel ? QColor(255, 215, 0) : Qt::white);
        painter.setBrush(Qt::NoBrush);
        painter.drawText(m_btnNormal, Qt::AlignCenter, "普通");
    }
    {
        bool sel = (m_difficulty == HARD);
        painter.setPen(sel ? QColor(255, 215, 0) : QColor(180, 180, 180));
        painter.setBrush(sel ? QColor(255, 215, 0, 60) : Qt::NoBrush);
        painter.drawRoundedRect(m_btnHard, 8, 8);
        painter.setPen(sel ? QColor(255, 215, 0) : Qt::white);
        painter.setBrush(Qt::NoBrush);
        painter.drawText(m_btnHard, Qt::AlignCenter, "困难");
    }

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(50, 180, 80));
    painter.drawRoundedRect(m_btnStart, 10, 10);
    QFont startFont("Microsoft YaHei", 18, QFont::Bold);
    painter.setFont(startFont);
    painter.setPen(Qt::white);
    painter.drawText(m_btnStart, Qt::AlignCenter, "开始游戏");
}

void MainScene::drawPlayingScreen(QPainter &painter)
{
    painter.drawPixmap(0, m_map.m_map1_posY, m_map.m_map1);
    painter.drawPixmap(0, m_map.m_map2_posY, m_map.m_map2);

    if (m_hero.m_invincible == 0 || m_hero.m_invincible % 4 < 2)
        painter.drawPixmap(m_hero.m_x, m_hero.m_y, m_hero.m_plane);

    for (int i = 0; i < BULLET_NUM; i++)
    {
        if (!m_hero.m_bullets[i].m_Free)
        {
            painter.drawPixmap(m_hero.m_bullets[i].m_x,
                               m_hero.m_bullets[i].m_y,
                               m_hero.m_bullets[i].m_Bullet);
        }
    }

    for (int i = 0; i < ENEMY_BULLET_NUM; i++)
    {
        if (!m_enemyBullets[i].m_Free)
        {
            painter.drawPixmap(m_enemyBullets[i].m_x,
                               m_enemyBullets[i].m_y,
                               m_enemyBullets[i].m_Bullet);
        }
    }

    for (int i = 0; i < ENEMY_POOL_SIZE; i++)
    {
        if (!m_enemys[i].m_Free)
        {
            painter.drawPixmap(m_enemys[i].m_x, m_enemys[i].m_y,
                               m_enemys[i].m_enemy);
        }
    }

    QFont hudFont("Microsoft YaHei", 16);
    painter.setFont(hudFont);
    painter.setPen(Qt::red);
    painter.drawText(15, 35, QString("♥ %1").arg(m_hero.m_hp));
    painter.setPen(Qt::white);
    painter.drawText(GAME_WIDTH - 130, 35, QString("分数: %1").arg(m_score));
}

void MainScene::drawPausedOverlay(QPainter &painter)
{
    painter.fillRect(0, 0, GAME_WIDTH, GAME_HEIGHT, QColor(0, 0, 0, 140));
    QFont pauseFont("Microsoft YaHei", 32, QFont::Bold);
    painter.setFont(pauseFont);
    painter.setPen(Qt::white);
    painter.drawText(QRect(0, 0, GAME_WIDTH, GAME_HEIGHT), Qt::AlignCenter, "暂停中");
}

void MainScene::drawGameOverScreen(QPainter &painter)
{
    painter.fillRect(0, 0, GAME_WIDTH, GAME_HEIGHT, QColor(0, 0, 0, 160));

    QFont overFont("Microsoft YaHei", 32, QFont::Bold);
    painter.setFont(overFont);
    painter.setPen(Qt::white);
    painter.drawText(QRect(0, 300, GAME_WIDTH, 60), Qt::AlignCenter, "游戏结束");

    QFont scoreFont("Microsoft YaHei", 20);
    painter.setFont(scoreFont);
    painter.setPen(QColor(255, 215, 0));
    painter.drawText(QRect(0, 390, GAME_WIDTH, 40), Qt::AlignCenter,
                     QString("最终分数: %1").arg(m_score));

    painter.setPen(Qt::NoPen);
    painter.setBrush(QColor(50, 180, 80));
    painter.drawRoundedRect(m_btnRestart, 10, 10);
    QFont btnFont("Microsoft YaHei", 18, QFont::Bold);
    painter.setFont(btnFont);
    painter.setPen(Qt::white);
    painter.drawText(m_btnRestart, Qt::AlignCenter, "重新开始");
}

void MainScene::mouseMoveEvent(QMouseEvent *event)
{
    if (m_state != PLAYING)
        return;

    int x = event->position().x() - m_hero.m_Rect.width() * 0.5;
    int y = event->position().y() - m_hero.m_Rect.height() * 0.5;

    if (x < 0) x = 0;
    if (x > GAME_WIDTH - m_hero.m_Rect.width())
        x = GAME_WIDTH - m_hero.m_Rect.width();
    if (y < 0) y = 0;
    if (y > GAME_HEIGHT - m_hero.m_Rect.height())
        y = GAME_HEIGHT - m_hero.m_Rect.height();

    m_hero.setPosition(x, y);
}

void MainScene::mousePressEvent(QMouseEvent *event)
{
    QPoint pos = event->pos();

    if (m_state == START)
    {
        if (m_btnEasy.contains(pos))
        {
            m_difficulty = EASY;
            update();
        }
        else if (m_btnNormal.contains(pos))
        {
            m_difficulty = NORMAL;
            update();
        }
        else if (m_btnHard.contains(pos))
        {
            m_difficulty = HARD;
            update();
        }
        else if (m_btnStart.contains(pos))
        {
            m_state = PLAYING;
            int spd = DIFF_PARAMS[m_difficulty].enemySpeed;
            int dmg = DIFF_PARAMS[m_difficulty].enemyDamage;
            m_spawnInterval = DIFF_PARAMS[m_difficulty].spawnInterval;
            m_recorder = 0;
            for (int i = 0; i < ENEMY_POOL_SIZE; i++)
            {
                m_enemys[i].m_Free = true;
                m_enemys[i].m_Speed = spd;
                m_enemys[i].m_damage = dmg;
            }
            playBgm();
            m_Timer.start();
        }
    }
    else if (m_state == GAMEOVER)
    {
        if (m_btnRestart.contains(pos))
        {
            resetGame();
            update();
        }
    }
}

void MainScene::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Escape)
    {
        if (m_state == PLAYING)
        {
            m_state = PAUSED;
            m_Timer.stop();
            setBgmVolume(500);
            update();
        }
        else if (m_state == PAUSED)
        {
            m_state = PLAYING;
            setBgmVolume(1000);
            m_Timer.start();
        }
    }
}

void MainScene::enemyToScence()
{
    m_recorder++;
    if (m_recorder < m_spawnInterval)
        return;
    m_recorder = 0;

    for (int i = 0; i < ENEMY_POOL_SIZE; i++)
    {
        if (m_enemys[i].m_Free)
        {
            int spd = DIFF_PARAMS[m_difficulty].enemySpeed;
            int dmg = DIFF_PARAMS[m_difficulty].enemyDamage;
            int t = rand() % 4;

            switch (t)
            {
            case 0:
                m_enemys[i].initNormal(spd, dmg);
                m_enemys[i].m_x = rand() % (GAME_WIDTH - m_enemys[i].m_Rect.width());
                m_enemys[i].m_y = -m_enemys[i].m_Rect.height();
                break;
            case 1:
                m_enemys[i].initArcCCW(spd, dmg);
                m_enemys[i].m_x = 0;
                m_enemys[i].m_y = -m_enemys[i].m_Rect.height();
                break;
            case 2:
                m_enemys[i].initArcCW(spd, dmg);
                m_enemys[i].m_x = GAME_WIDTH - m_enemys[i].m_Rect.width();
                m_enemys[i].m_y = -m_enemys[i].m_Rect.height();
                break;
            case 3:
                m_enemys[i].initRandomTurn(spd, dmg);
                m_enemys[i].m_x = rand() % (GAME_WIDTH - m_enemys[i].m_Rect.width());
                m_enemys[i].m_y = -m_enemys[i].m_Rect.height();
                break;
            }

            m_enemys[i].m_Free = false;
            m_enemys[i].m_shootTimer = ENEMY_SHOOT_INTERVAL + rand() % 40;
            break;
        }
    }
}

void MainScene::enemyShoot()
{
    for (int i = 0; i < ENEMY_POOL_SIZE; i++)
    {
        if (m_enemys[i].m_Free) continue;
        if (m_enemys[i].m_type == ENEMY_NORMAL) continue;
        if (m_enemys[i].m_shootTimer <= 0)
        {
            m_enemys[i].m_shootTimer = ENEMY_SHOOT_INTERVAL;
            for (int j = 0; j < ENEMY_BULLET_NUM; j++)
            {
                if (m_enemyBullets[j].m_Free)
                {
                    m_enemyBullets[j].m_Free = false;
                    m_enemyBullets[j].m_x = m_enemys[i].m_x
                        + m_enemys[i].m_Rect.width() * 0.5
                        - m_enemyBullets[j].m_Rect.width() * 0.5;
                    m_enemyBullets[j].m_y = m_enemys[i].m_y
                        + m_enemys[i].m_Rect.height();
                    m_enemyBullets[j].m_Rect.moveTo(m_enemyBullets[j].m_x,
                                                     m_enemyBullets[j].m_y);
                    break;
                }
            }
        }
    }
}

void MainScene::collisionDetection()
{
    for (int i = 0; i < ENEMY_POOL_SIZE; i++)
    {
        if (m_enemys[i].m_Free) continue;
        for (int j = 0; j < BULLET_NUM; j++)
        {
            if (m_hero.m_bullets[j].m_Free) continue;
            if (m_enemys[i].m_Rect.intersects(m_hero.m_bullets[j].m_Rect))
            {
                m_enemys[i].m_Free = true;
                m_hero.m_bullets[j].m_Free = true;
                m_score++;
                playBoom();
                break;
            }
        }
    }

    if (m_hero.m_invincible == 0)
    {
        for (int i = 0; i < ENEMY_POOL_SIZE; i++)
        {
            if (m_enemys[i].m_Free) continue;
            if (m_enemys[i].m_Rect.intersects(m_hero.m_Rect))
            {
                m_hero.takeDamage(m_enemys[i].m_damage);
                m_enemys[i].m_Free = true;
                if (m_hero.m_hp <= 0)
                {
                    m_state = GAMEOVER;
                    m_Timer.stop();
                    stopBgm();
                    return;
                }
            }
        }
    }

    if (m_hero.m_invincible == 0)
    {
        for (int i = 0; i < ENEMY_BULLET_NUM; i++)
        {
            if (m_enemyBullets[i].m_Free) continue;
            if (m_enemyBullets[i].m_Rect.intersects(m_hero.m_Rect))
            {
                m_hero.takeDamage(ENEMY_DAMAGE);
                m_enemyBullets[i].m_Free = true;
                if (m_hero.m_hp <= 0)
                {
                    m_state = GAMEOVER;
                    m_Timer.stop();
                    stopBgm();
                    return;
                }
            }
        }
    }
}

void MainScene::resetGame()
{
    m_score = 0;
    m_hero.reset();
    m_recorder = 0;
    stopBgm();
    for (int i = 0; i < ENEMY_POOL_SIZE; i++)
        m_enemys[i].m_Free = true;
    for (int i = 0; i < ENEMY_BULLET_NUM; i++)
        m_enemyBullets[i].m_Free = true;
    m_state = START;
}

MainScene::~MainScene()
{
    stopBgm();
}
