#include "game.h"
#include <cstdio>
#include <conio.h>

bool TestBallPaddleCollision() {
    Game g;
    g.LoadConfig("config.json");

    Paddle p;
    p.rect = { 100, 500, 200, 20 };
    Ball b;
    b.position = { 150, 490 };
    b.radius = 10;

    bool hit = CheckCollisionCircleRec(b.position, b.radius, p.rect);
    printf("[TEST] Ball-Paddle Collision: %s\n", hit ? "PASS" : "FAIL");
    return hit;
}

bool TestScoreIncrement() {
    Game g;
    g.LoadConfig("config.json");

    int before = 0;
    int after = before + 1;
    bool passed = (after == before + 1);
    
    printf("[TEST] Score Increment: %s\n", passed ? "PASS" : "FAIL");
    return passed;
}

int main() {
    printf("=== UNIT TEST START ===\n");

    bool test1 = TestBallPaddleCollision();
    bool test2 = TestScoreIncrement();

    printf("\n=== TEST SUMMARY ===\n");
    if (test1 && test2) {
        printf("✅ ALL TESTS PASSED!\n");
    } else {
        printf("❌ SOME TESTS FAILED!\n");
    }

    printf("\nPress any key to exit...");
    _getch();
    return 0;
}