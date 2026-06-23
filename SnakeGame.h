#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include "raylib.h"

class SnakeGame {
public:
    SnakeGame();
    ~SnakeGame();
    void Run();

private:
    static const int MAX_SNAKE = 100;
    static const int MAX_WALL = 10;
    static const int MAX_NUMBER_WALL = 25;

    void InitGame();
    void HandleInput();
    void Update();
    void Draw();
    void DrawUI();
    float hg_abs(float val);
    void RespawnOrange(); // Метод для безопасного спавна апельсина

    Camera3D camera;

    float x[MAX_SNAKE];
    float z[MAX_SNAKE];
    float wallX[MAX_NUMBER_WALL][MAX_WALL];
    float wallZ[MAX_NUMBER_WALL][MAX_WALL];
    int wallLength[MAX_NUMBER_WALL];
    int actualWallCount;
    int length;

    int dx;
    int dz;

    float foodX;
    float foodZ;

    float orangeX;
    float orangeZ;
    bool isOrangeActive;
    bool isBoosted;
    double boostEndTime;

    double lastMoveTime;

    int score;
    int level;
    int targetFood;
    double moveDelay;

    bool isCountingDown;
    double countDownStart;
    int countDownCurrent;

    bool isGameOver;
    double gameOverStart;
    int totalScore;

    float watermelonX;
    float watermelonZ;
    bool isWatermelonActive;
    bool wasWatermelonSpawned;
    double watermelonSpawnTime;
    double watermelonTimeLimit;

    void RespawnWatermelon();

};

#endif // SNAKE_GAME_H
