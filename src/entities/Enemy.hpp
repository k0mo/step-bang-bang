#pragma once
#include <raylib.h>
#include "../core/GridConfig.hpp"

class Enemy {
protected:
    int hp;
    int assignedLane;
    int progressNumber = 0;

    static constexpr float STEP_DISTANCE = (GridConfig::OUTER_RADIUS - GridConfig::DAMAGE_BORDER) / 3.0f;
    static constexpr int TOTAL_LANES = 16;

public:
    Enemy(int h, int l) {
        hp = h;
        assignedLane = l;
    }
    virtual ~Enemy() = default;

    virtual void Update(int step) {
        if(step == 1) {
            Advance();
        }
    };

    virtual void Draw(Vector2 center) const = 0;

    virtual void Advance() {
        progressNumber++;
    };
    virtual void TakeDamage() {
        hp--;
    };

    bool IsDead() const {
        return hp <= 0;
    };

    //16レーンのうちどのレーンか
    int GetLane() const {
        return assignedLane;
    };

    //中心への進度
    int GetProgress() const {
        return progressNumber;
    }

    //各レーンの中心角度(ラジアン)
    float GetAngleRadians() const {
        return assignedLane * (PI / 8.0f) - (PI / 2.0f) - (PI / 16.0f);
    }

    //現在の半径
    float GetCurrentRadius() const {
        return GridConfig::OUTER_RADIUS - (progressNumber * STEP_DISTANCE);
    }

    //今接している円の円周
    float GetCircumference() const {
        return 2.0f * PI * GetCurrentRadius();
    }

    //各レーンの弧の長さ
    float GetLaneArcLength() const {
        return GetCircumference() / TOTAL_LANES;
    }
};

