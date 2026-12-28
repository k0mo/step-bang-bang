#pragma once
#include <raylib.h>

enum class PauseAction {
    None, Resume, Restart, BackToTitle
};

class PauseMenu {
    private:
    float const buttonWidth = 200.0f;
    float const buttonHeight = 150.0f;
    float const padding = 200.0f;
    float const margin = 140.0f;
    float screenW = static_cast<float>(GetScreenWidth());
    float screenH = static_cast<float>(GetScreenHeight());

    Rectangle resumeButton = {140.0f, screenH / 2.0f - buttonHeight / 2.0f, buttonWidth, buttonHeight};
    Rectangle restartButton = {resumeButton.x + buttonWidth + padding, screenH / 2.0f - buttonHeight / 2.0f, buttonWidth, buttonHeight};
    Rectangle backButton = {restartButton.x + buttonWidth + padding, screenH / 2.0f - buttonHeight / 2.0f, buttonWidth, buttonHeight};

    void DrawButton(Rectangle rect, const char* text, bool isHovered) const;

    public:
    PauseAction Update();
    void Draw( int screenW , int screenH);
};
