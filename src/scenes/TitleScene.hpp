#pragma once

#include "Scene.hpp"
#include <string>
#include <raylib.h>

class TitleScene : public Scene {
private:
    float enteredBpm;
    std::string bpmText = "120";
    bool isInputFocused = false;
    Rectangle inputBox = {540.0f, 360.0f, 200.0f, 60.0f};

    void DrawBpmInput();
    void UpdateBpmInput();
public:
    // 基底クラス(Sceneクラス)がマネージャー向けのポインタを保持する設計なので
    // 受け取った参照をそのままSceneに送り、Sceneにある変数managerに参照を保持させる
    explicit TitleScene(SceneManager *m) : Scene(m) {};
    void Update(float deltaTime) override;
    void Draw() override;
    float GetBpm()  {
       return enteredBpm;
    };
    void SetBpm(float bpm);
};
