#include <raylib.h>
#include "GameScene.hpp"
#include "ResultScene.hpp"
#include "../core/SceneManager.hpp"
#include "../core/Sequencer.hpp"
#include <cmath>
#include <iostream>
#include <random>
#include <algorithm>


    GameScene::GameScene(SceneManager *m) : Scene(m) {
        currentBpm = manager -> GetBpm();
        sequencer.SetBpm(manager -> GetBpm());

        metronomeSfx1 = LoadSound("src/assets/metronome_1.wav");
        metronomeSfx2 = LoadSound("src/assets/metronome_2.wav");
        SetSoundPitch(metronomeSfx1, 0.1f);
        SetSoundVolume(metronomeSfx1, 0.4f);

        SpawnEnemies();

    }

    GameScene::~GameScene() {
        UnloadSound(metronomeSfx1);
        UnloadSound(metronomeSfx2);
    }

    void GameScene:: Update(float dt) {
        // ポーズ画面の処理
        if (IsKeyPressed(KEY_P)) {
            isPaused = !isPaused;
            return;
        }

        if (isPaused) {
            PauseAction action = pauseMenu.Update();
            if (action == PauseAction::Resume) {
                isPaused = false;
            } else if (action == PauseAction::Restart) {
                manager -> ChangeScene(std::make_unique<GameScene>(manager));
            } else if (action == PauseAction::BackToTitle) {
                manager -> ChangeScene(std::make_unique<TitleScene>(manager));
            }
            return;
        }
        gameTimer += dt;
        sequencer.Update(dt);
        gun.Update(sequencer.getCurrentStep());

        if (sequencer.ConsumeRotationTrigger()) {
            int step = sequencer.getCurrentStep();

            if (step % 4 == 0) {
                PlaySound(metronomeSfx2);
            } else {
                PlaySound(metronomeSfx1);
            }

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
                SpawnEnemies();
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
                        totalScore += (*eIt) -> GetScore();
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

        // hp表示
        DrawText(TextFormat("HP: %d", hp), 20, 20, 30, WHITE);
        // bpm表示
        DrawText(TextFormat("BPM : %.0f", currentBpm), 20, 60, 30, WHITE);

        // totalScore表示
        DrawText(TextFormat("SCORE : %d" , totalScore), 20, 100, 30, WHITE);

        if (isPaused) {
            pauseMenu.Draw(screenW, screenH);
        }
    }

    void GameScene::DrawGrid(Vector2 center, int activeStep) const {
        const Color gridColor = Fade(WHITE, 0.8f);
        const int dashCount = 128;
        const int totalSegments = dashCount * 2;
        const float angleStep = (2.0 * PI) / totalSegments;

        const float stepDegrees = 360.0f / GridConfig::TOTAL_LANES;

        // DrawCircleLines(center.x, center.y, innerRadius, WHITE);
        DrawCircleLines(center.x, center.y, GridConfig::OUTER_RADIUS, WHITE);
        DrawCircleLines(center.x, center.y, GridConfig::DAMAGE_BORDER, RED);

        for (float divider = GridConfig::DAMAGE_BORDER + GridConfig::STEP_DISTANCE; divider < GridConfig::OUTER_RADIUS; divider += GridConfig::STEP_DISTANCE) {
            for (int s = 0; s < totalSegments; s += 2) {
                float a1 = s * angleStep;
                float a2 = (s + 1) * angleStep;

                Vector2 p1 = {center.x + cosf(a1) * divider, center.y + sinf(a1) * divider};
                Vector2 p2 = {center.x + cosf(a2) * divider, center.y + sinf(a2) * divider};

                DrawLineV(p1, p2, gridColor);
            }
        }

        for (int i = 0; i < GridConfig::TOTAL_LANES; ++i) {
            float angle = i * (PI / 8.0f) - (PI / 2.0f);
            Vector2 start = {
                center.x + cosf(angle) * GridConfig::DAMAGE_BORDER,
                center.y + sinf(angle) * GridConfig::DAMAGE_BORDER
            };

            Vector2 end = {
                center.x + cosf(angle) * GridConfig::OUTER_RADIUS,
                center.y + sinf(angle) * GridConfig::OUTER_RADIUS
            };

            DrawLineV(start, end, WHITE);
        }

        // 現在のステップの背景に半透明の図形い描画
        float startAngle = (activeStep - 1) * stepDegrees - 90.0f;
        float endAngle = activeStep * stepDegrees - 90.0f;
        DrawRing(center, GridConfig::DAMAGE_BORDER, GridConfig::OUTER_RADIUS, startAngle, endAngle, 16, Fade(WHITE, 0.3f));
    }

    //このメソッドにそれぞれの敵に異なるレーンを割り当てる処理も書く
    void GameScene::SpawnEnemies() {
        std::random_device rd;
        std::mt19937 gen(rd());

        //ランダム出現数
        std::uniform_int_distribution<int> countDist(3, 8);
        //敵の種類をランダムに選ぶ
        std::uniform_int_distribution<int> enemyDist(0, 1);

        //レーン数を持つvectorを作りそれをシャッフル
        std::vector<int> lanes = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15};
        std::shuffle(lanes.begin(), lanes.end(), gen);

        appearEnemyNum = countDist(gen);

        //enemiesの中身を、レーンを割り当てて生成
        for (int i = 0; i < appearEnemyNum; i++) {
            int lane = lanes[i];
            if (enemyDist(gen) == 0) {
                enemies.push_back(std::make_unique<NormalEnemy>(lane));
            } else if (enemyDist(gen) == 1) {
                enemies.push_back(std::make_unique<TankEnemy>(lane));
            }
        }

    }
