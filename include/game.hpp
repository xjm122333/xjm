#ifndef GAME_HPP
#define GAME_HPP

#include <string>

// 游戏常量
const int GAME_WIDTH = 60;
const int GAME_HEIGHT = 15;
const float GRAVITY = 0.8f;
const float JUMP_FORCE = -5.0f;
const int GROUND_Y = GAME_HEIGHT - 2;
const float OBSTACLE_SPEED = 1.0f;
const float COIN_SPEED = 1.0f;
const int COIN_SCORE = 10;
const std::string SAVE_FILE = "dino_save.dat";

// 游戏状态
enum GameState {
    MENU_STATE,
    GAME_STATE,
    GAME_OVER_STATE
};

// 恐龙
struct Dinosaur {
    int x = 5;
    float y = GROUND_Y;
    float velocity = 0.0f;
    bool isJumping = false;
};

// 障碍物
struct Obstacle {
    int x = GAME_WIDTH + 10;
    bool isActive = false;
};

// 金币
struct Coin {
    int x = GAME_WIDTH + 15;
    int y = GROUND_Y - 3;
    bool isActive = false;
};

// 存档
struct GameSaveData {
    int highScore = 0;
    float maxDistance = 0.0f;
    int currentScore = 0;
    float currentDistance = 0.0f;
};

// 全局游戏数据
extern GameState currentState;
extern Dinosaur dino;
extern Obstacle cactus;
extern Coin coin;
extern int score;
extern int highScore;
extern float distance;
extern float maxDistance;

void resetGame();
void updateGameLogic();
bool checkCollision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2);
void saveGame();
void loadGame();
std::string toString(auto val);

#endif
