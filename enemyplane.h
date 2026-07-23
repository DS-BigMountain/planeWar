#ifndef ENEMYPLANE_H
#define ENEMYPLANE_H
#include <QPixmap>
#include "config.h"

class enemyPlane
{
public:
    enemyPlane();
    void updatePosition();
    void initNormal(int speed, int damage);
    void initArcCCW(int speed, int damage);
    void initArcCW(int speed, int damage);
    void initRandomTurn(int speed, int damage);

    QPixmap m_enemy;
    int m_x;
    int m_y;
    QRect m_Rect;
    bool m_Free;
    int m_Speed;
    int m_damage;
    int m_type;
    int m_phase;
    int m_turnDir;
    int m_shootTimer;
    int m_startX;
    int m_progress;
};

#endif // ENEMYPLANE_H
