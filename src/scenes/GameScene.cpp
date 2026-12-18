#include <raylib.h>
#include "GameScene.hpp"
#include "ResultScene.hpp"
#include "../core/SceneManager.hpp"
#include "../core/Sequencer.hpp"
#include <cmath>
#include <iostream>
#include <random>


    GameScene::GameScene(SceneManager *m) : Scene(m) {
        sequencer.SetBpm(manager -> GetBpm());

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> laneDist(0, 15);
        std::uniform_int_distribution<int> countDist(1, 8);

        appearEnemyNum = countDist(gen);

        for (int i = 0; i < appearEnemyNum; i++) {
            randomLane = laneDist(gen);
            enemies.push_back(std::make_unique<NormalEnemy>(randomLane));
        }
    }

    void GameScene:: Update(float dt) {
        gameTimer += dt;
        sequencer.Update(dt);
        gun.Update(sequencer.getCurrentStep());

        if (sequencer.ConsumeRotationTrigger()) {
            int step = sequencer.getCurrentStep();

            for (auto it = enemies.begin(); it != enemies.end();) {
                (*it) -> Update(step);

                if ((*it) -> GetProgress() >= 3) {
                    it = enemies.erase(it);
                    hp--;
                } else {
                    ++it;
                }
            }

            if (hp <= 0) {
                manager -> ChangeScene(std::make_unique<ResultScene>(manager, false, score));
                return;
            }

            if (step == 1) {
                // ランダムエンジンの初期化
                std::random_device rd;
                std::mt19937 gen(rd());
                std::uniform_int_distribution<int> laneDist(0, 15);
                std::uniform_int_distribution<int> countDist(1, 8);

                appearEnemyNum = countDist(gen);

                for (int i = 0; i < appearEnemyNum; i++) {
                    randomLane = laneDist(gen);
                    enemies.push_back(std::make_unique<NormalEnemy>(randomLane));
                }
            }

        }

        if (IsKeyPressed(KEY_SPACE)) {
            bullets.emplace_back(gun.GetCurrentLane());
        }

        for (auto bIt = bullets.begin(); bIt != bullets.end();) {
            bIt -> Update(dt);
            bool bulletHit = false;

            // 敵のレーンと銃のcurrentlaneが一致している、かつ、敵のradiusが銃の長さ以下になったときダメージをおって敵が消える
            for (auto eIt = enemies.begin(); eIt != enemies.end();) {
                if (bIt -> GetLane() == (*eIt) -> GetLane() && bIt -> GetDistance() >= (*eIt) -> GetCurrentRadius()) {
                    if ((*eIt) -> GetProgress() == 0) {
                        ++eIt;
                    } else {
                        (*eIt) -> TakeDamage();
                        if ((*eIt) -> IsDead()) {
                        score ++;
                        eIt = enemies.erase(eIt);
                        }
                        bulletHit = true;
                        break;
                    }
                } else {
                    ++eIt;
                }
            }
            // 敵に当たった、もしくは円から外れたら玉消す
            if (bulletHit || bIt -> IsOutOfBounds()) {
                bIt = bullets.erase(bIt);
            } else {
                ++bIt;
            }
        }
    }

    void GameScene:: Draw() {
        Vector2 center = {(float)screenW / 2.0f, (float)screenH / 2.0f};
        DrawGrid(center, sequencer.getCurrentStep());
        gun.Draw();

        for (const auto& enemy : enemies) {
            enemy -> Draw(center);
        }
        for (const auto& bullet : bullets) {
            bullet.Draw(center);
        }

        DrawText(TextFormat("HP: %d", hp), 20, 20, 30, WHITE);
    }

    void GameScene::DrawGrid(Vector2 center, int activeStep) const {
        const float innerRadius = 40.0f;
        const float outerRadius = 400.0f;
        const float damageBorder = 100.0f;
        const int totalLines = 16;
        const Color gridColor = Fade(WHITE, 0.8f);
        const float step = (outerRadius - damageBorder) / 3.0f;
        const int dashCount = 128;
        const int totalSegments = dashCount * 2;
        const float angleStep = (2.0 * PI) / totalSegments;

        const float stepDegrees = 360.0f / totalLines;

        DrawCircleLines(center.x, center.y, innerRadius, WHITE);
        DrawCircleLines(center.x, center.y, outerRadius, WHITE);
        DrawCircleLines(center.x, center.y, damageBorder, WHITE);

        for (float divider = damageBorder + step; divider < outerRadius; divider += step) {
            for (int s = 0; s < totalSegments; s += 2) {
                float a1 = s * angleStep;
                float a2 = (s + 1) * angleStep;

                Vector2 p1 = {center.x + cosf(a1) * divider, center.y + sinf(a1) * divider};
                Vector2 p2 = {center.x + cosf(a2) * divider, center.y + sinf(a2) * divider};

                DrawLineV(p1, p2, gridColor);
            }
        }

        for (int i = 0; i < totalLines; ++i) {
            float angle = i * (PI / 8.0f) - (PI / 2.0f);
            Vector2 start = {
                center.x + cosf(angle) * innerRadius,
                center.y + sinf(angle) * innerRadius
            };

            Vector2 end = {
                center.x + cosf(angle) * outerRadius,
                center.y + sinf(angle) * outerRadius
            };

            DrawLineV(start, end, WHITE);
        }

        // 現在のステップの背景に半透明の図形い描画
        float startAngle = (activeStep - 1) * stepDegrees - 90.0f;
        float endAngle = activeStep * stepDegrees - 90.0f;
        DrawRing(center, innerRadius, outerRadius, startAngle, endAngle, 16, Fade(WHITE, 0.3f));


    }
