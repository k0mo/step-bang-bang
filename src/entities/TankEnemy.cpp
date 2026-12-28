#include "TankEnemy.hpp"
#include <cmath>

void TankEnemy::Update(int step) {
    Enemy::Update(step);
}


void TankEnemy::Draw(Vector2 center) const {
    float radius = GetCurrentRadius();
    float enemySize = GetLaneArcLength() * 0.8f;
    float angleRad = GetAngleRadians();

    //方角
    Vector2 dir = {cosf(angleRad), sinf(angleRad)};
    //頂点の計算でdirに垂直なベクトルが必要になる
    Vector2 perp = {-dir.y, dir.x};


    //頂点の座標
    Vector2 vTip = {center.x + dir.x * radius, center.y + dir.y * radius};

    //高さをenemySizeにして、他二つの頂点を求める
    float height = enemySize;
    float halfBase = enemySize / 2.0f;

    Vector2 baseCenter = {vTip.x + dir.x * height, vTip.y + dir.y * height};
    //vTipに立った時のleftとright
    Vector2 vLeft = {baseCenter.x - perp.x * halfBase, baseCenter.y - perp.y * halfBase};
    Vector2 vRight = {baseCenter.x + perp.x * halfBase, baseCenter.y + perp.y * halfBase};

    if (GetProgress() == 0) {
        Color color = Fade(WHITE, 0.5f);
        DrawTriangle(vTip, vRight, vLeft, color);
    } else {
        Color color = WHITE;
        DrawTriangle(vTip, vRight, vLeft, hp == 1 ? damagedColor : color);
    }
}
