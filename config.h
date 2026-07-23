#ifndef CONFIG_H
#define CONFIG_H

#define GAME_WIDTH 600
#define GAME_HEIGHT 1024
#define GAME_TITLE "飞机大战 v1.2"
#define GAME_ICON ":/res/ico.png"
#define GAME_RATE 20

#define GAME_MAP ":/res/backGround.png"
#define GAME_MAP_SPEED 2
#define HERO_PATH ":/res/main.png"

#define BULLET_PATH ":/res/mainZidan.png"
#define BULLET_SPEED 5
#define BULLET_NUM 30
#define BULLET_INTERVAL 20

#define ENEMY_PATH ":/res/difang.png"
#define ENEMY_BULLET_PATH ":/res/difangZidan.png"
#define ENEMY_BULLET_SPEED 4
#define ENEMY_BULLET_NUM 60
#define ENEMY_SHOOT_INTERVAL 75
#define ENEMY_DAMAGE 1

#define SPECIAL_1_PATH ":/res/1.png"
#define SPECIAL_2_PATH ":/res/2.png"
#define SPECIAL_3_PATH ":/res/3.png"

#define RANDOM_TURN_Y (GAME_HEIGHT / 3)

#define ENEMY_POOL_SIZE 25

#define HERO_MAX_HP 5
#define HERO_INVINCIBLE_TICKS 25

enum EnemyType {
    ENEMY_NORMAL,
    ENEMY_ARC_CCW,
    ENEMY_ARC_CW,
    ENEMY_RANDOM_TURN
};

enum GameState {
    START,
    PLAYING,
    PAUSED,
    GAMEOVER
};

enum Difficulty {
    EASY,
    NORMAL,
    HARD
};

struct DifficultyParams {
    int spawnInterval;
    int enemySpeed;
    int enemyDamage;
};

const DifficultyParams DIFF_PARAMS[] = {
    {32,  3, 1},
    {24,  5, 2},
    {18,  7, 3}
};

#endif // CONFIG_H
