#include <raylib.h>
#include <vector>
#include <memory>
#include "../core/Sequencer.hpp"
#include "../entities/NormalEnemy.hpp"
#include "../entities/TankEnemy.hpp"
#include "../entities/Gun.hpp"
#include "../entities/Bullet.hpp"
#include "Scene.hpp"
#include "../core/GridConfig.hpp"
#include "../scenes/TitleScene.hpp"
#include "../panels/PauseMenu.hpp"

class SceneManager;

class GameScene :  public Scene {
private:
    PauseMenu pauseMenu;

    float gameTimer = 0.0f;
    int score = 0;
    int screenW = GetScreenWidth();
    int screenH = GetScreenHeight();
    Sequencer sequencer;
    Gun gun;
    std::vector<std::unique_ptr<Enemy>> enemies;
    std::vector<Bullet> bullets;
    // 0~15レーンの乱数を格納するやつ
    int randomLane;
    int appearEnemyNum;
    int hp = 3;
    float currentBpm = 120.0f;
    bool isPaused = false;
    int totalScore = 0;

    Sound metronomeSfx1;
    Sound metronomeSfx2;

    void DrawGrid(Vector2 center, int activeStep) const;
    void SpawnEnemies();

public:
    explicit GameScene(SceneManager *m);
    ~GameScene();
    void Update(float dt) override;
    void Draw() override;
};
