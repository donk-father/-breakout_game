#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <vector>
#include <string>

// 游戏状态机（替代散乱bool）
enum GameState {
    GAME_START,
    GAME_PLAYING,
    GAME_GAME_OVER
};

// 砖块配置（从JSON加载）
struct GameConfig {
    int screenWidth;
    int screenHeight;
    int brickRows;
    int brickCols;
    float brickWidth;
    float brickHeight;
    float brickSpacing;
    float ballRadius;
    int maxLives;
    float paddleSpeed;
    float ballSpeedX;
    float ballSpeedY;
};

struct Paddle {
    Rectangle rect;
    float speed;
    Color color;
};

struct Ball {
    Vector2 position;
    float radius;
    Vector2 speed;
    Color color;
    bool isActive;
};

struct Brick {
    Rectangle rect;
    Color color;
    bool isBroken;
    bool isSpecial;
    int hitCount;
    int currentHits;
};

class Game {
public:
    Game();
    ~Game();

    void LoadConfig(const std::string& path);
    void Init();
    void Update();
    void Draw();
    bool ShouldClose() const;

    // 测试用接口
    GameConfig GetConfig() const { return config; }
    std::vector<Brick>& GetBricks() { return bricks; }
    std::vector<Ball>& GetBalls() { return balls; }
    Paddle& GetPaddle() { return paddle; }
    int& GetScore() { return score; }
    int& GetLives() { return lives; }
    GameState GetState() const { return state; }

private:
    void InitBricks();
    void SpawnNewBall(Vector2 pos, Vector2 speed);
    void ResetGame();
    int LoadHighScore();
    void SaveHighScore(int score);

    GameConfig config;
    GameState state;

    Paddle paddle;
    std::vector<Ball> balls;
    std::vector<Brick> bricks;

    int score;
    int lives;
    int highScore;
};

#endif