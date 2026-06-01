#include "../include/game.hpp"
#include <fstream>
#include <sstream>
#include <chrono>
#include <thread>
#include <cstdlib>
#include <ctime>

GameState currentState = MENU_STATE;
Dinosaur dino;
Obstacle cactus;
Coin coin;
int score = 0;
int highScore = 0;
float distance = 0.0f;
float maxDistance = 0.0f;

void resetGame() {
    score = 0;
    distance = 0.0f;
    dino.y = GROUND_Y;
    dino.velocity = 0;
    dino.isJumping = false;
    cactus.x = GAME_WIDTH + 10;
    cactus.isActive = false;
    coin.x = GAME_WIDTH + 15;
    coin.isActive = false;
}

bool checkCollision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2) {
    return (x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2);
}

void updateGameLogic() {
    if (currentState != GAME_STATE) return;

    dino.velocity += GRAVITY;
    dino.y += dino.velocity;
    if (dino.y >= GROUND_Y) {
        dino.y = GROUND_Y;
        dino.velocity = 0;
        dino.isJumping = false;
    }

    distance += 0.05f;

    static int obstacleTimer = 0;
    if (!cactus.isActive && obstacleTimer++ > (rand() % 30 + 30)) {
        cactus.x = GAME_WIDTH;
        cactus.isActive = true;
        obstacleTimer = 0;
    }
    if (cactus.isActive) {
        cactus.x -= OBSTACLE_SPEED;
        if (cactus.x < -2) cactus.isActive = false;
    }

    static int coinTimer = 0;
    if (!coin.isActive && coinTimer++ > (rand() % 50 + 50)) {
        coin.x = GAME_WIDTH;
        coin.y = GROUND_Y - 3 - (rand() % 3);
        coin.isActive = true;
        coinTimer = 0;
    }
    if (coin.isActive) {
        coin.x -= COIN_SPEED;
        if (cactus.x < -2) coin.isActive = false;
    }

    if (checkCollision(dino.x, (int)dino.y, 2, 2, cactus.x, GROUND_Y - 2, 1, 3) && cactus.isActive) {
        currentState = GAME_OVER_STATE;
        if (score > highScore) highScore = score;
        if (distance > maxDistance) maxDistance = distance;
        saveGame();
        return;
    }

    if (checkCollision(dino.x, (int)dino.y, 2, 2, coin.x, coin.y, 1, 1) && coin.isActive) {
        score += COIN_SCORE;
        coin.isActive = false;
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(30));
}

void saveGame() {
    GameSaveData data;
    data.highScore = highScore;
    data.maxDistance = maxDistance;
    data.currentScore = score;
    data.currentDistance = distance;
    std::ofstream file(SAVE_FILE, std::ios::binary);
    if (file) file.write((char*)&data, sizeof(data));
}

void loadGame() {
    GameSaveData data;
    std::ifstream file(SAVE_FILE, std::ios::binary);
    if (file) {
        file.read((char*)&data, sizeof(data));
        highScore = data.highScore;
        maxDistance = data.maxDistance;
        score = data.currentScore;
        distance = data.currentDistance;
    }
}

std::string toString(auto val) {
    std::ostringstream oss;
    oss << val;
    return oss.str();
}
