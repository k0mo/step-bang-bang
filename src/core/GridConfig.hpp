#pragma once

namespace GridConfig {
    constexpr float DAMAGE_BORDER = 50.0f;
    constexpr float OUTER_RADIUS = 350.0f;
    constexpr int TOTAL_LANES = 16;
    constexpr int STEP_COUNT = 3;
    constexpr int STEP_DISTANCE = (OUTER_RADIUS - DAMAGE_BORDER) / STEP_COUNT;
}
