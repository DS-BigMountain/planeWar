#ifndef BULLET_H
#define BULLET_H
#include <QPixmap>
#include "config.h"

class bullet
{
public:
    bullet();
    void updatePosition();

    QPixmap m_Bullet;
    int m_x;
    int m_y;
    int m_Speed;
    bool m_Free;
    QRect m_Rect;
    int m_direction;
};

#endif // BULLET_H
