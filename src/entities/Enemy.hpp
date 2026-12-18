#pragma once
#include <raylib.h>

class Enemy {
protected:
    int hp;
    int assignedLane;
    int progressNumber = 0;

    static constexpr float OUTER_RADIUS = 400.0f;
    static constexpr float DAMAGE_BORDER = 100.0f;
    static constexpr float STEP_DISTANCE = (OUTER_RADIUS - DAMAGE_BORDER) / 3.0f;
    static constexpr int TOTAL_LANES = 16;


public:
    Enemy(int h, int l) {
        hp = h;
        assignedLane = l;
    }
    virtual ~Enemy() = default;

    virtual void Update(int step) = 0;
    virtual void Draw(Vector2 center) const = 0;
    virtual void Advance() = 0;
    virtual void TakeDamage() {
        hp--;
    };

    bool IsDead() const {
        return hp <= 0;
    };

    int GetLane() const {
        return assignedLane;
    };

    int GetProgress() const {
        return progressNumber;
    }

    float GetAngleRadians() const {
        return assignedLane * (PI / 8.0f) - (PI / 2.0f) - (PI / 16.0f);
    }

    float GetCurrentRadius() const {
        return OUTER_RADIUS - (progressNumber * STEP_DISTANCE);
    }

    float GetCircumference() const {
        return 2.0f * PI * GetCurrentRadius();
    }

    float GetLaneArcLength() const {
        return GetCircumference() / TOTAL_LANES;
    }
};

