#include "bullet.h"
#include "config.h"

bullet::bullet()
{
    m_Bullet.load(BULLET_PATH);

    m_x = GAME_WIDTH * 0.5 - m_Bullet.width() * 0.5;
    m_y = GAME_HEIGHT;

    m_Free = true;

    m_Speed = BULLET_SPEED;
    m_direction = -1;

    m_Rect.setWidth(m_Bullet.width());
    m_Rect.setHeight(m_Bullet.height());
    m_Rect.moveTo(m_x,m_y);
}

void bullet::updatePosition()
{
    if(m_Free)
    {
        return;
    }

    m_y += m_direction * m_Speed;
    m_Rect.moveTo(m_x, m_y);

    if (m_direction < 0 && m_y <= -m_Rect.height())
    {
        m_Free = true;
    }
    if (m_direction > 0 && m_y >= GAME_HEIGHT + m_Rect.height())
    {
        m_Free = true;
    }
}
