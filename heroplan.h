#ifndef HEROPLAN_H
#define HEROPLAN_H
#include "config.h"
#include "bullet.h"

#include<QPixmap>
#include<QRect>

class heroPlan
{
public:
    heroPlan();
    void shoot();
    void setPosition(int x, int y);
    void reset();
    void takeDamage(int damage);

    QPixmap m_plane;
    int m_x;
    int m_y;
    int m_hp;
    int m_invincible;

    QRect m_Rect;
    bullet m_bullets[BULLET_NUM];
    int m_recorder;
};

#endif // HEROPLAN_H
