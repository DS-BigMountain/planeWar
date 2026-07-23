#include "enemyplane.h"
#include <cmath>

enemyPlane::enemyPlane()
{
    m_enemy.load(ENEMY_PATH);
    m_x = 0;
    m_y = 0;
    m_Free = true;
    m_Speed = DIFF_PARAMS[NORMAL].enemySpeed;
    m_damage = DIFF_PARAMS[NORMAL].enemyDamage;
    m_type = ENEMY_NORMAL;
    m_phase = 0;
    m_turnDir = 0;
    m_shootTimer = 0;
    m_startX = 0;
    m_progress = 0;
    m_Rect.setWidth(m_enemy.width());
    m_Rect.setHeight(m_enemy.height());
    m_Rect.moveTo(m_x, m_y);
}

void enemyPlane::initNormal(int speed, int damage)
{
    m_enemy.load(ENEMY_PATH);
    m_type = ENEMY_NORMAL;
    m_Speed = speed;
    m_damage = damage;
    m_Rect.setWidth(m_enemy.width());
    m_Rect.setHeight(m_enemy.height());
}

void enemyPlane::initArcCCW(int speed, int damage)
{
    m_enemy.load(SPECIAL_1_PATH);
    m_type = ENEMY_ARC_CCW;
    m_Speed = speed;
    m_damage = damage;
    m_progress = 0;
    m_Rect.setWidth(m_enemy.width());
    m_Rect.setHeight(m_enemy.height());
    m_startX = 0;
}

void enemyPlane::initArcCW(int speed, int damage)
{
    m_enemy.load(SPECIAL_2_PATH);
    m_type = ENEMY_ARC_CW;
    m_Speed = speed;
    m_damage = damage;
    m_progress = 0;
    m_Rect.setWidth(m_enemy.width());
    m_Rect.setHeight(m_enemy.height());
    m_startX = GAME_WIDTH - m_Rect.width();
}

void enemyPlane::initRandomTurn(int speed, int damage)
{
    m_enemy.load(SPECIAL_3_PATH);
    m_type = ENEMY_RANDOM_TURN;
    m_Speed = speed;
    m_damage = damage;
    m_phase = 0;
    m_turnDir = 0;
    m_Rect.setWidth(m_enemy.width());
    m_Rect.setHeight(m_enemy.height());
}

void enemyPlane::updatePosition()
{
    if (m_Free)
        return;

    m_shootTimer--;

    switch (m_type)
    {
    case ENEMY_NORMAL:
        m_y += m_Speed;
        m_Rect.moveTo(m_x, m_y);
        if (m_y >= GAME_HEIGHT + m_Rect.height())
            m_Free = true;
        break;

    case ENEMY_ARC_CCW:
    {
        m_y += m_Speed;
        m_progress += m_Speed;
        double ratio = static_cast<double>(m_progress) / (GAME_HEIGHT + 200);
        if (ratio > 1.0) ratio = 1.0;
        double bend = std::sin(ratio * 3.14159) * (GAME_WIDTH - m_Rect.width() * 2);
        m_x = m_startX + static_cast<int>(bend);
        m_Rect.moveTo(m_x, m_y);
        if (m_y >= GAME_HEIGHT + m_Rect.height())
            m_Free = true;
        break;
    }

    case ENEMY_ARC_CW:
    {
        m_y += m_Speed;
        m_progress += m_Speed;
        double ratio = static_cast<double>(m_progress) / (GAME_HEIGHT + 200);
        if (ratio > 1.0) ratio = 1.0;
        double bend = std::sin(ratio * 3.14159) * (GAME_WIDTH - m_Rect.width() * 2);
        m_x = m_startX - static_cast<int>(bend);
        m_Rect.moveTo(m_x, m_y);
        if (m_y >= GAME_HEIGHT + m_Rect.height())
            m_Free = true;
        break;
    }

    case ENEMY_RANDOM_TURN:
    {
        if (m_phase == 0)
        {
            m_y += m_Speed;
            if (m_y >= RANDOM_TURN_Y)
            {
                m_phase = 1;
                m_turnDir = (rand() % 2 == 0) ? -1 : 1;
            }
        }
        else
        {
            m_y += m_Speed;
            m_x += m_turnDir * m_Speed;
        }
        m_Rect.moveTo(m_x, m_y);
        if (m_x < -m_Rect.width() || m_x > GAME_WIDTH + m_Rect.width()
            || m_y > GAME_HEIGHT + m_Rect.height())
            m_Free = true;
        break;
    }
    }
}
