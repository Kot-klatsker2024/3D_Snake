#include "SnakeGame.h"
#include <string>

SnakeGame::SnakeGame() {
    SetConfigFlags(FLAG_WINDOW_UNDECORATED | FLAG_FULLSCREEN_MODE);
    InitWindow(0, 0, "3D Snake Game");
    SetTargetFPS(GetMonitorRefreshRate(GetCurrentMonitor()));

    totalScore = 0;

    camera = {0};
    camera.position = (Vector3){0.0f, 22.0f, 15.0f};
    camera.target = (Vector3){0.0f, 0.0f, 0.0f};
    camera.up = (Vector3){0.0f, 1.0f, 0.0f};
    camera.fovy = 55.0f;

    level = 1;
    targetFood = 5;
    score = 0;

    InitGame();
}

SnakeGame::~SnakeGame() {
    CloseWindow();
}

void SnakeGame::InitGame() {
    x[0] = 2; x[1] = 1; x[2] = 0;
    z[0] = 0; z[1] = 0; z[2] = 0;

    for (int i = 3; i < MAX_SNAKE; i++) {
        x[i] = 0; z[i] = 0;
    }

    for (int i = 0; i < MAX_NUMBER_WALL; i++) {
        wallLength[i] = 0;
        for (int j = 0; j < MAX_WALL; j++) {
            wallX[i][j] = 0; wallZ[i][j] = 0;
        }
    }

    length = 3;
    dx = 1;
    dz = 0;

    foodX = GetRandomValue(-9, 9);
    foodZ = GetRandomValue(-9, 9);

    isOrangeActive = false;
    isBoosted = false;
    boostEndTime = 0.0;

    RespawnOrange();

    isWatermelonActive = false;
    wasWatermelonSpawned = false;
    watermelonSpawnTime = 0.0;
    watermelonTimeLimit = 3.0;



    lastMoveTime = GetTime();
    actualWallCount = 0;

    moveDelay = 0.2 - (level - 1) * 0.015;
    if (moveDelay < 0.065) moveDelay = 0.065;

    isCountingDown = true;
    countDownStart = GetTime();
    countDownCurrent = 3;

    isGameOver = false;
    gameOverStart = 0.0;

    // Внешний периметр
    for (int i = 0; i < 8; i++) {
        wallX[actualWallCount][i] = -10 + i;
        wallZ[actualWallCount][i] = -10;
    }
    wallLength[actualWallCount++] = 8;
    for (int i = 0; i < 8; i++) {
        wallX[actualWallCount][i] = 3 + i;
        wallZ[actualWallCount][i] = -10;
    }
    wallLength[actualWallCount++] = 8;

    for (int i = 0; i < 8; i++) {
        wallX[actualWallCount][i] = -10 + i;
        wallZ[actualWallCount][i] = 10;
    }
    wallLength[actualWallCount++] = 8;
    for (int i = 0; i < 8; i++) {
        wallX[actualWallCount][i] = 3 + i;
        wallZ[actualWallCount][i] = 10;
    }
    wallLength[actualWallCount++] = 8;

    for (int i = 0; i < 7; i++) {
        wallX[actualWallCount][i] = -10;
        wallZ[actualWallCount][i] = -9 + i;
    }
    wallLength[actualWallCount++] = 7;
    for (int i = 0; i < 7; i++) {
        wallX[actualWallCount][i] = -10;
        wallZ[actualWallCount][i] = 3 + i;
    }
    wallLength[actualWallCount++] = 7;

    for (int i = 0; i < 7; i++) {
        wallX[actualWallCount][i] = 10;
        wallZ[actualWallCount][i] = -9 + i;
    }
    wallLength[actualWallCount++] = 7;

    for (int i = 0; i < 7; i++) {
        wallX[actualWallCount][i] = 10;
        wallZ[actualWallCount][i] = 3 + i;
    }
    wallLength[actualWallCount++] = 7;

    int targetRandomWalls = 5;
    int spawnedRandomWalls = 0;
    int attempts = 0;

    while (spawnedRandomWalls < targetRandomWalls && attempts < 500) {
        attempts++;
        int choice = GetRandomValue(1, 2);
        int randomValue = GetRandomValue(2, 5);

        float tempX[MAX_WALL] = {0};
        float tempZ[MAX_WALL] = {0};

        if (choice == 1) {
            int randX = GetRandomValue(-7, 7);
            int randZ = GetRandomValue(-7, 7 - randomValue);
            for (int str = 0; str < randomValue; str++) {
                tempX[str] = randX; tempZ[str] = randZ + str;
            }
        } else {
            int randX = GetRandomValue(-7, 7 - randomValue);
            int randZ = GetRandomValue(-7, 7);
            for (int str = 0; str < randomValue; str++) {
                tempX[str] = randX + str; tempZ[str] = randZ;
            }
        }

        bool isValid = true;
        for (int s = 0; s < randomValue; s++) {
            if (tempZ[s] >= -2 && tempZ[s] <= 2 && tempX[s] >= -1 && tempX[s] <= 4) {
                isValid = false;
                break;
            }
            for (int w = 0; w < actualWallCount; w++) {
                for (int k = 0; k < wallLength[w]; k++) {
                    float distX = hg_abs(tempX[s] - wallX[w][k]);
                    float distZ = hg_abs(tempZ[s] - wallZ[w][k]);
                    if (distX < 2 && distZ < 2) { isValid = false; break; }
                }
                if (!isValid) break;
            }
            if (!isValid) break;
        }

        if (isValid) {
            for (int s = 0; s < randomValue; s++) {
                wallX[actualWallCount][s] = tempX[s];
                wallZ[actualWallCount][s] = tempZ[s];
            }
            wallLength[actualWallCount] = randomValue;
            actualWallCount++;
            spawnedRandomWalls++;
        }
    }
}

void SnakeGame::RespawnOrange() {
    do {
        orangeX = GetRandomValue(-9, 9);
        orangeZ = GetRandomValue(-9, 9);
    } while (orangeX == foodX && orangeZ == foodZ);
}

void SnakeGame::RespawnWatermelon() {
    do {
        watermelonX = GetRandomValue(-9, 9);
        watermelonZ = GetRandomValue(-9, 9);
    } while ((watermelonX == foodX && watermelonZ == foodZ) ||
             (isOrangeActive && watermelonX == orangeX && watermelonZ == orangeZ));
}



void SnakeGame::HandleInput() {
    if (isCountingDown || isGameOver) return;

    if ((IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D)) && dx != -1) { dx = 1;  dz = 0; }
    if ((IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A)) && dx != 1) { dx = -1; dz = 0; }
    if ((IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) && dz != 1) { dx = 0;  dz = -1; }
    if ((IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) && dz != -1) { dx = 0;  dz = 1; }
}

void SnakeGame::Update() {
    double currentTime = GetTime();
    if (isWatermelonActive && GetTime() - watermelonSpawnTime > watermelonTimeLimit) {
        isWatermelonActive = false;
    }


    if (isGameOver) {
        if (currentTime - gameOverStart > 3.0) { CloseWindow(); }
        return;
    }

    if (isCountingDown) {
        double elapsed = currentTime - countDownStart;
        if (elapsed < 1.0) countDownCurrent = 3;
        else if (elapsed < 2.0) countDownCurrent = 2;
        else if (elapsed < 3.0) countDownCurrent = 1;
        else if (elapsed < 3.8) countDownCurrent = 0;
        else { isCountingDown = false; lastMoveTime = GetTime(); }
        return;
    }

    double currentDelay = moveDelay;
    if (isBoosted) {
        if (currentTime > boostEndTime) {
            isBoosted = false;
        } else {
            currentDelay = moveDelay / 3.0;
        }
    }

    if (currentTime - lastMoveTime > currentDelay) {
        for (int i = length + 1; i > 0; i--) {
            x[i] = x[i-1];
            z[i] = z[i-1];
        }
        x[0] += dx;
        z[0] += dz;

        if (x[0] < -10) x[0] = 9;
        else if (x[0] > 10) x[0] = -9;
        if (z[0] < -10) z[0] = 9;
        else if (z[0] > 10) z[0] = -9;

        for(int j = 0; j < actualWallCount; j++){
            for(int k = 0; k < wallLength[j]; k++){
                for(int i = 1; i < length-1; i++){
                    if((x[i] == x[0] && z[i] == z[0]) || (x[0] == wallX[j][k] && z[0] == wallZ[j][k])){
                        isGameOver = true;
                        gameOverStart = GetTime();
                        return;
                    }
                }
            }
        }

        for(int i = 0; i < actualWallCount; i++){
            for(int j = 0; j < wallLength[i]; j++){
                for(int k = 1; k < length - 1; k++){
                    if((foodX == wallX[i][j] && foodZ == wallZ[i][j]) || (foodX == x[k] && foodZ == z[k]) ||
                       (isOrangeActive && orangeX == wallX[i][j] && orangeZ == wallZ[i][j]) || (isOrangeActive && orangeX == x[k] && orangeZ == z[k])){
                        foodX = GetRandomValue(-9, 9);
                        foodZ = GetRandomValue(-9, 9);
                        RespawnOrange();
                    }
                }
            }
        }

        if (x[0] == foodX && z[0] == foodZ) {
            length++;
            score++;
            totalScore++;

            if (score >= targetFood) {
                level++;
                targetFood += 2;
                score = 0;
                InitGame();
                return;
            } else {
                foodX = GetRandomValue(-9, 9);
                foodZ = GetRandomValue(-9, 9);

                if (totalScore > 0 && totalScore % 10 == 0) {
                    isOrangeActive = true;
                    RespawnOrange();
                }
            }
        }

        if (isOrangeActive && x[0] == orangeX && z[0] == orangeZ) {
            length++;
            isOrangeActive = false;
            isBoosted = true;
            boostEndTime = GetTime() + 3.0;
        }

        if (!wasWatermelonSpawned && !isWatermelonActive && !isCountingDown) {
            if (GetRandomValue(1, 100) <= 5) {
                isWatermelonActive = true;
                wasWatermelonSpawned = true;
                watermelonSpawnTime = GetTime();
                RespawnWatermelon();
            }
        }

        if (isWatermelonActive) {
            for (int i = 0; i < actualWallCount; i++) {
                for (int j = 0; j < wallLength[i]; j++) {
                    if (watermelonX == wallX[i][j] && watermelonZ == wallZ[i][j]) {
                        RespawnWatermelon();
                    }
                }
            }
        }

        if (isWatermelonActive && x[0] == watermelonX && z[0] == watermelonZ) {
            length += 3;
            isWatermelonActive = false;
        }


        lastMoveTime = currentTime;
    }
}

void SnakeGame::Draw() {
    BeginDrawing();
    ClearBackground((Color){ 20, 50, 25, 255 });
    BeginMode3D(camera);
    DrawCube((Vector3){0.0f, -0.05f, 0.0f}, 20.8f, 0.1f, 20.8f, (Color){ 225, 198, 153, 255 });

    DrawCube((Vector3){foodX, 0.5f, foodZ}, 0.8f, 0.8f, 0.8f, MAROON);

    if (isOrangeActive) {
        DrawCube((Vector3){orangeX, 0.5f, orangeZ}, 0.8f, 0.8f, 0.8f, ORANGE);
    }

     if (isWatermelonActive) {
        Color watermelonColor = (Color){ 50, 205, 50, 255 };
        if ((int)(GetTime() * 10) % 2 == 0) {
            watermelonColor = (Color){ 34, 139, 34, 255 };
        }
        DrawCube((Vector3){watermelonX, 0.5f, watermelonZ}, 1.2f, 1.2f, 1.2f, watermelonColor);
    }

    for (int i = 0; i < length; i++) DrawCube((Vector3){x[i], 0.5f, z[i]}, 0.8f, 0.8f, 0.8f, (Color){ 46, 117, 60, 255 });

    for(int j = 0; j < actualWallCount; j++)
        for(int i = 0; i < wallLength[j]; i++)
            DrawCube((Vector3){wallX[j][i], 0.5f, wallZ[j][i]}, 0.8f, 0.8f, 0.8f, (Color){ 70, 40, 15, 255 });
    EndMode3D();
    DrawUI();
    EndDrawing();
}

void SnakeGame::DrawUI() {
    std::string levelStr = "LEVEL: " + std::to_string(level);
    std::string foodStr  = "APPLES: " + std::to_string(score) + " / " + std::to_string(targetFood);
    DrawText(levelStr.c_str(), 30, 30, 32, (Color){ 235, 220, 200, 255 });
    DrawText(foodStr.c_str(), 30, 70, 32, (Color){ 235, 220, 200, 255 });

    // Вывод таймера апельсинового буста
    if (isBoosted) {
        double timeLeft = boostEndTime - GetTime();
        if (timeLeft < 0) timeLeft = 0;
        std::string boostStr = "BOOST: " + std::to_string(timeLeft).substr(0, 3) + "s";
        DrawText(boostStr.c_str(), 30, 110, 32, ORANGE);
    }

    if (isCountingDown) {
        std::string countStr = (countDownCurrent > 0) ? std::to_string(countDownCurrent) : "GO!";
        Color textColor = (countDownCurrent > 0) ? (Color){ 235, 220, 200, 255 } : (Color){ 76, 185, 96, 255 };
        int fontSize = 120;
        int textWidth = MeasureText(countStr.c_str(), fontSize);
        DrawText(countStr.c_str(), (GetScreenWidth() - textWidth) / 2, (GetScreenHeight() - fontSize) / 2, fontSize, textColor);
    }

    if (isGameOver) {
        std::string overStr = "GAME OVER";
        int fontSize = 140;
        int textWidth = MeasureText(overStr.c_str(), fontSize);
        DrawText(overStr.c_str(), (GetScreenWidth() - textWidth) / 2 + 5, (GetScreenHeight() - fontSize) / 2 + 5, fontSize, (Color){ 10, 10, 10, 180 });
        DrawText(overStr.c_str(), (GetScreenWidth() - textWidth) / 2, (GetScreenHeight() - fontSize) / 2, fontSize, RED);
    }
}
void SnakeGame::Run() {
    while (!WindowShouldClose()) {
        HandleInput();
        Update();
        if (WindowShouldClose())break;
        Draw();
    }
}

float SnakeGame::hg_abs(float val) {
    return (val < 0) ? -val : val;
}
