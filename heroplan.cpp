#include "heroplan.h"
#include "config.h"

heroPlan::heroPlan()
{
    m_plane.load(HERO_PATH);
    m_x = (GAME_WIDTH - m_plane.width()) * 0.5;
    m_y = GAME_HEIGHT - m_plane.height();
    m_Rect.setWidth(m_plane.width());
    m_Rect.setHeight(m_plane.height());
    m_Rect.moveTo(m_x, m_y);
    m_recorder = 0;
    m_hp = HERO_MAX_HP;
    m_invincible = 0;
}

void heroPlan::setPosition(int x, int y)
{
    m_x = x;
    m_y = y;
    m_Rect.moveTo(m_x, m_y);
}

void heroPlan::shoot()
{
    m_recorder++;
    if (m_recorder < BULLET_INTERVAL)
    {
        return;
    }
    m_recorder = 0;
    for (int i = 0; i < BULLET_NUM; i++)
    {
        if (m_bullets[i].m_Free)
        {
            m_bullets[i].m_Free = false;
            m_bullets[i].m_x = m_x + m_Rect.width() * 0.5 - 30;
            m_bullets[i].m_y = m_y;
            break;
        }
    }
}

void heroPlan::reset()
{
    m_x = (GAME_WIDTH - m_plane.width()) * 0.5;
    m_y = GAME_HEIGHT - m_plane.height();
    m_Rect.moveTo(m_x, m_y);
    m_hp = HERO_MAX_HP;
    m_invincible = 0;
    m_recorder = 0;
    for (int i = 0; i < BULLET_NUM; i++)
    {
        m_bullets[i].m_Free = true;
    }
}

void heroPlan::takeDamage(int damage)
{
    if (m_invincible > 0)
        return;
    m_hp -= damage;
    if (m_hp < 0)
        m_hp = 0;
    m_invincible = HERO_INVINCIBLE_TICKS;
}
