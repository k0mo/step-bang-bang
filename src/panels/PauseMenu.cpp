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

    DrawButton(resumeButton, "RESUME", hoverResume);
    DrawButton(restartButton, "RESTART", hoverRestart);
    DrawButton(backButton, "BACK", hoverBack);


}

void PauseMenu::DrawButton (Rectangle rect, const char* text, bool isHovered) const {
    Color color = isHovered ? WHITE : GRAY;
    DrawRectangleLinesEx(rect, 10.0f, color);

    int fontSize = 30;
    int textWidth = MeasureText(text, fontSize);
    // テキストの中心座標を計算
    int textX = static_cast<int> (rect.x + (rect.width - textWidth) / 2.0f);
    int textY = static_cast<int> (rect.y + (rect.height - fontSize) / 2.0f);

    DrawText(text, textX, textY, fontSize, color);
}
