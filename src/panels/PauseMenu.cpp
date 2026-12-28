#include <raylib.h>
#include "PauseMenu.hpp"

PauseAction PauseMenu::Update() {
    Vector2 mousePos = GetMousePosition();

    bool hoverResume = CheckCollisionPointRec(mousePos, resumeButton);
    bool hoverRestart = CheckCollisionPointRec(mousePos, restartButton);
    bool hoverBack = CheckCollisionPointRec(mousePos, backButton);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (hoverResume) return PauseAction::Resume;
        if (hoverRestart) return PauseAction::Restart;
        if (hoverBack) return PauseAction::BackToTitle;
    }

    return PauseAction::None;
}

void PauseMenu::Draw(int screenW, int screenH) {
    Vector2 mousePos = GetMousePosition();

    bool hoverResume = CheckCollisionPointRec(mousePos, resumeButton);
    bool hoverRestart = CheckCollisionPointRec(mousePos, restartButton);
    bool hoverBack = CheckCollisionPointRec(mousePos, backButton);

    // ポーズ画面の背景にあたる
    DrawRectangle(0, 0, screenW, screenH, Fade(BLACK, 0.6f));

    DrawRectangleLinesEx(resumeButton, 10.0f , hoverResume ? WHITE : GRAY);
    DrawRectangleLinesEx(restartButton, 10.0f , hoverRestart ? WHITE : GRAY);
    DrawRectangleLinesEx(backButton, 10.0f, hoverBack ? WHITE : GRAY);
}
