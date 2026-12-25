#include "TitleScene.hpp"
#include "../core/SceneManager.hpp"
#include "GameScene.hpp"
#include "raylib.h"

void TitleScene::Update(float deltaTime) {
    TitleScene::UpdateBpmInput();

    if (IsKeyPressed(KEY_ENTER)) {
        manager -> SetBpm(enteredBpm);
        manager -> ChangeScene(std::make_unique<GameScene>(manager));
    }

}

void TitleScene::Draw() {
    DrawText("TITLE", GetScreenWidth() / 2 - MeasureText("TITLE", 150) / 2, GetScreenHeight() / 2 - MeasureText("TITLE", 150) / 2, 150, DARKGRAY);
    DrawText("push enter to start", GetScreenWidth() / 2 - MeasureText("push enter to start", 50) / 2, 500 , 50, DARKGRAY);
    TitleScene::DrawBpmInput();
}

void TitleScene::UpdateBpmInput() {
    // マウスの左クリックが押された時、inputBoxの上にカーソルがあればフォーカスをtrueに
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        isInputFocused = CheckCollisionPointRec(GetMousePosition(), inputBox);
    }

    // isInputFocusedだったら文字取得
    if (isInputFocused) {
        // このループで一文字ずつ入力していくことで入力操作を実装
        int key = GetCharPressed();
        while (key > 0) {
            if (key >= '0' && key <= '9' && bpmText.size() < 3) {
                bpmText.push_back(static_cast<char>(key));
            }
            key = GetCharPressed();
        }
        // backspaceが押された時
        if (IsKeyPressed(KEY_BACKSPACE) && !bpmText.empty()) {
            bpmText.pop_back();
        }
    }
    // bpmTextの数字をint型に変換してenteredBpmに入れる
    if (IsKeyPressed(KEY_ENTER)) {
        if (!bpmText.empty()) {
            enteredBpm = std::stof(bpmText); // stringからfloat
            if (enteredBpm < 30.0f) enteredBpm = 30.0f;
            if (enteredBpm > 300.0f) enteredBpm = 300.0f;
        } else {
            // bpmTextが空なら120をenteredBpmに代入
            enteredBpm = 120.0f;
        }
    }
}

void TitleScene::DrawBpmInput() {
    // 初期状態のinputBox
    DrawRectangleRec(inputBox, DARKGRAY);

    // inputにフォーカスが当たったときのを処理をはらんだrectangle
    // 線の厚さを決められるdrawrectanglelinesメソッド
    DrawRectangleLinesEx(inputBox, 2, isInputFocused ? WHITE : GRAY);

    DrawText("BPM", static_cast<int>(inputBox.x), static_cast<int>(inputBox.y) - 35, 30, LIGHTGRAY);
    DrawText(bpmText.c_str(), static_cast<int>(inputBox.x) + 12, static_cast<int>(inputBox.y) + 10, 40, WHITE);

}
