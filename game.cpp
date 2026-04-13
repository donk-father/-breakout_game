#include "game.h"
#include <fstream>
#include <cstring>
#include "raylib.h"

// 简易JSON解析（仅读取配置）
#include <string>

static std::string LoadFileText(const std::string& path) {
    FILE* f = fopen(path.c_str(), "r");
    if (!f) return "";
    fseek(f, 0, SEEK_END);
    int size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char* buf = new char[size + 1];
    fread(buf, 1, size, f);
    buf[size] = 0;
    std::string s = buf;
    delete[] buf;
    fclose(f);
    return s;
}

static int GetJsonInt(const std::string& json, const char* key) {
    size_t k = json.find(key);
    size_t c = json.find(':', k);
    size_t e = json.find(',', c);
    if (e == std::string::npos) e = json.find('}', c);
    return std::stoi(json.substr(c + 1, e - c - 1));
}

Game::Game() : state(GAME_START), score(0), lives(0), highScore(0) {}
Game::~Game() { CloseWindow(); }

void Game::LoadConfig(const std::string& path) {
    std::string json = LoadFileText(path);
    config.screenWidth = GetJsonInt(json, "screenWidth");
    config.screenHeight = GetJsonInt(json, "screenHeight");
    config.brickRows = GetJsonInt(json, "brickRows");
    config.brickCols = GetJsonInt(json, "brickCols");
    config.brickWidth = GetJsonInt(json, "brickWidth");
    config.brickHeight = GetJsonInt(json, "brickHeight");
    config.brickSpacing = GetJsonInt(json, "brickSpacing");
    config.ballRadius = GetJsonInt(json, "ballRadius");
    config.maxLives = GetJsonInt(json, "maxLives");
    config.paddleSpeed = GetJsonInt(json, "paddleSpeed");
    config.ballSpeedX = GetJsonInt(json, "ballSpeedX");
    config.ballSpeedY = GetJsonInt(json, "ballSpeedY");
}

void Game::Init() {
    SetTargetFPS(60);
    InitWindow(config.screenWidth, config.screenHeight, "Breakout | Refactored");
    highScore = LoadHighScore();
    ResetGame();
}

void Game::ResetGame() {
    score = 0;
    lives = config.maxLives;
    state = GAME_PLAYING;

    // 板子
    paddle.rect = {
        (float)config.screenWidth / 2 - 120,
        (float)config.screenHeight - 60,
        240, 30
    };
    paddle.speed = config.paddleSpeed;
    paddle.color = RED;

    // 球
    balls.clear();
    balls.push_back({
        {(float)config.screenWidth/2, (float)config.screenHeight/2},
        config.ballRadius,
        {config.ballSpeedX, config.ballSpeedY},
        WHITE, true
    });

    // 砖块
    InitBricks();
}

void Game::InitBricks() {
    bricks.clear();
    int total = config.brickRows * config.brickCols;
    int specialTarget = total / 5;
    int specialCount = 0;

    for (int i = 0; i < config.brickRows; i++) {
        for (int j = 0; j < config.brickCols; j++) {
            bool special = (specialCount < specialTarget) && (GetRandomValue(0,99) < 20);
            if (special) specialCount++;

            int hits = special ? GetRandomValue(4,6) : GetRandomValue(1,3);

            Brick b;
            b.rect.x = config.brickSpacing + j * (config.brickWidth + config.brickSpacing);
            b.rect.y = 50 + i * (config.brickHeight + config.brickSpacing);
            b.rect.width = config.brickWidth;
            b.rect.height = config.brickHeight;
            b.color = special ? YELLOW : Color{
                (unsigned char)GetRandomValue(50,255),
                (unsigned char)GetRandomValue(50,255),
                (unsigned char)GetRandomValue(50,255),255};
            b.isBroken = false;
            b.isSpecial = special;
            b.hitCount = hits;
            b.currentHits = 0;

            bricks.push_back(b);
        }
    }
}

void Game::SpawnNewBall(Vector2 pos, Vector2 speed) {
    for (auto& b : balls) {
        if (!b.isActive) {
            b = {pos, config.ballRadius, speed, GREEN, true};
            return;
        }
    }
    balls.push_back({pos, config.ballRadius, speed, GREEN, true});
}

void Game::Update() {
    switch (state) {
        case GAME_START:
            state = GAME_PLAYING;
            break;

        case GAME_PLAYING: {
            // 移动板子
            if (IsKeyDown(KEY_LEFT) && paddle.rect.x > 0)
                paddle.rect.x -= paddle.speed;
            if (IsKeyDown(KEY_RIGHT) && paddle.rect.x + paddle.rect.width < config.screenWidth)
                paddle.rect.x += paddle.speed;

            // 更新球
            int activeBalls = 0;
            for (auto& ball : balls) {
                if (!ball.isActive) continue;
                activeBalls++;

                ball.position.x += ball.speed.x;
                ball.position.y += ball.speed.y;

                // 边界反弹
                if (ball.position.x - ball.radius <= 0 || ball.position.x + ball.radius >= config.screenWidth)
                    ball.speed.x *= -1;
                if (ball.position.y - ball.radius <= 0)
                    ball.speed.y *= -1;
                if (ball.position.y + ball.radius >= config.screenHeight) {
                    ball.isActive = false;
                    continue;
                }

                // 碰板子
                if (CheckCollisionCircleRec(ball.position, ball.radius, paddle.rect) && ball.speed.y > 0) {
                    ball.speed.y *= -1;
                    ball.position.y = paddle.rect.y - ball.radius;
                    float hitOffset = (ball.position.x - (paddle.rect.x + paddle.rect.width/2)) / (paddle.rect.width/2);
                    ball.speed.x = hitOffset * 8.0f;
                }

                // 碰砖块
                for (auto& brick : bricks) {
                    if (brick.isBroken) continue;
                    if (CheckCollisionCircleRec(ball.position, ball.radius, brick.rect)) {
                        brick.currentHits++;
                        score++;
                        ball.speed.y *= -1;

                        if (brick.currentHits >= brick.hitCount) {
                            brick.isBroken = true;
                            if (brick.isSpecial) {
                                SpawnNewBall(ball.position, {-ball.speed.x, ball.speed.y});
                            }
                        }
                        break;
                    }
                }
            }

            // 生命判断
            if (activeBalls == 0) {
                lives--;
                if (lives > 0) {
                    SpawnNewBall({(float)config.screenWidth/2, (float)config.screenHeight/2},
                                 {(float)config.ballSpeedX, (float)config.ballSpeedY});
                } else {
                    state = GAME_GAME_OVER;
                    if (score > highScore) {
                        highScore = score;
                        SaveHighScore(highScore);
                    }
                }
            }

            // 全部砖块击碎
            bool allBroken = true;
            for (auto& b : bricks) if (!b.isBroken) { allBroken = false; break; }
            if (allBroken) {
                InitBricks();
                balls.clear();
                SpawnNewBall({(float)config.screenWidth/2, (float)config.screenHeight/2},
                             {(float)config.ballSpeedX, (float)config.ballSpeedY});
            }
            break;
        }

        case GAME_GAME_OVER:
            if (IsKeyPressed(KEY_R) || IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                ResetGame();
            }
            break;
    }
}

void Game::Draw() {
    BeginDrawing();
    ClearBackground(BLACK);

    switch (state) {
        case GAME_PLAYING:
            DrawRectangleRec(paddle.rect, paddle.color);
            for (auto& b : balls) if (b.isActive) DrawCircleV(b.position, b.radius, b.color);
            for (auto& brick : bricks) {
                if (brick.isBroken) continue;
                Color c = brick.color;
                c.a = 255 * (1.0f - (float)brick.currentHits / brick.hitCount);
                DrawRectangleRec(brick.rect, c);
                DrawRectangleLinesEx(brick.rect, 2, BLACK);

                char txt[8];
                sprintf(txt, "%d", brick.hitCount - brick.currentHits);
                DrawText(txt, brick.rect.x + 10, brick.rect.y + 2, 16, BLACK);
            }

            DrawText(TextFormat("SCORE: %d", score), 20, 20, 30, WHITE);
            DrawText(TextFormat("LIVES: %d", lives), 220, 20, 30, WHITE);
            DrawText(TextFormat("HIGH: %d", highScore), config.screenWidth - 200, 20, 30, GOLD);
            break;

        case GAME_GAME_OVER:
            DrawText("GAME OVER", config.screenWidth/2 - 180, 200, 60, RED);
            DrawText(TextFormat("SCORE: %d", score), config.screenWidth/2 - 120, 300, 40, WHITE);
            DrawText("PRESS R TO RETRY", config.screenWidth/2 - 180, 400, 30, SKYBLUE);
            break;

        default: break;
    }

    EndDrawing();
}

bool Game::ShouldClose() const {
    return WindowShouldClose();
}

int Game::LoadHighScore() {
    FILE* f = fopen("highscore.txt", "r");
    int v = 0;
    if (f) { fscanf(f, "%d", &v); fclose(f); }
    return v;
}

void Game::SaveHighScore(int s) {
    FILE* f = fopen("highscore.txt", "w");
    if (f) { fprintf(f, "%d", s); fclose(f); }
}