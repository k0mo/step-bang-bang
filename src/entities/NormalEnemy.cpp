#include "NormalEnemy.hpp"
#include <cmath>

void NormalEnemy::Update(int step) {
    if(step == 1) {
        Advance();
    }
}

void NormalEnemy::Draw(Vector2 center) const {
    float radius = GetCurrentRadius();
    float enemySize = GetLaneArcLength() * 0.8f;
    float angleRad = GetAngleRadians();

    Vector2 pos = {
        center.x + cosf(angleRad) * radius,
        center.y + sinf(angleRad) * radius
    };
    Rectangle rec = {pos.x, pos.y, enemySize, enemySize};
    Vector2 origin = {0.0f, enemySize / 2.0f};

    float rotationDeg = angleRad * RAD2DEG;

    if (GetProgress() == 0) {
        DrawRectanglePro(rec, origin, rotationDeg, Fade(WHITE, 0.5f));
    } else {
        DrawRectanglePro(rec, origin, rotationDeg, WHITE);
    }
}

void NormalEnemy::Advance() {
    progressNumber++;
}
