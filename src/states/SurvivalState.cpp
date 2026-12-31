// SurvivalState.cpp
#include "core/Game.h"
#include <cmath>

void Game::UpdateSurvival() {
    if (!player.isAlive && !gameOverSoundPlayed) {
        PlaySound(assets.gameOverSound);
        gameOverSoundPlayed = true;
    }

    if (!player.isAlive) {
        if (IsKeyPressed(KEY_P)) currentState = GameState::MENU;
        float scale = (float)GetScreenWidth() / 1280.0f;
        Rectangle btnRec = { GetScreenWidth() / 2.0f - 130.0f * scale, GetScreenHeight() / 2.0f + 90.0f * scale, 260.0f * scale, 55.0f * scale };
        if (CheckCollisionPointRec(GetMousePosition(), btnRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            currentState = GameState::MENU;
        }
    }

    if (player.isAlive && !isPaused) {
        if (currentCutscene == CutsceneType::SURVIVAL_INTRO) {
            cutsceneTimer--;
            if (friendY < 30.0f) friendY += 2.0f; 
            
            if (cutsceneTimer == 120) {
                cameraShakeTimer = 20;
                PlaySound(assets.bossScream2Sound);
                friendRedEye = true;
            }
            if (cutsceneTimer <= 0) currentCutscene = CutsceneType::NONE;
        }
        else {
            UpdateTimers();
            player.UpdateMovement(platforms, gravity, jumpForce, crates);
            player.UpdateCombat(camera, bullets, assets);
            UpdateBullets();
            UpdateItems();
            UpdateCrates();

            // เอฟเฟกต์บอสลอยกลับขึ้นฟ้าหลังจากคำรามเสร็จ
            if (friendY > -600.0f) {
                friendY -= 5.0f;
            }

            // ระบบ Wave
            if (waveAnnounceTimer > 0) waveAnnounceTimer--;

            int aliveZombies = 0;
            for (auto& e : enemies) {
                if (e.state != ZombieState::DEAD) aliveZombies++;
            }

            if (aliveZombies == 0 && enemiesToSpawn <= 0) {
                currentWave++; 
                if (currentWave > 1) {
                    crates.push_back(Crate(player.x - 150, 450));
                    crates.push_back(Crate(player.x + 150, 450));
                    PlaySound(assets.pickupSound);
                }
                
                enemiesToSpawn = currentWave * 4 + 2; 
                waveSpawnTimer = 180; 
                waveAnnounceTimer = 180; 

                PlaySound(assets.bossScream2Sound);
                cameraShakeTimer = 30;
            }

            if (enemiesToSpawn > 0) {
                waveSpawnTimer--;
                if (waveSpawnTimer <= 0) {
                    
                    // สั่งให้เฉพาะ Host เท่านั้นที่เสกซอมบี้เข้าฉากได้
                    if (isHost) {
                        float zombieSpeed = 1.0f + (currentWave * 0.25f);
                        if (zombieSpeed > 5.0f) zombieSpeed = 5.0f; 
                        int zombieHp = 3 + (currentWave / 2);

                        float dropX = GetRandomValue(800, 1150); 
                        float dropY = -200.0f;

                        Enemy newZombie(dropX, dropY, zombieSpeed);
                        newZombie.hp = zombieHp;
                        newZombie.maxHp = zombieHp;
                        
                        enemies.push_back(newZombie);
                    }
                    
                    enemiesToSpawn--;
                    waveSpawnTimer = GetRandomValue(20, 80); 
                }
            }
            UpdateEnemies(); 
        }

        // กล้องโหมด Survival
        if (currentCutscene == CutsceneType::SURVIVAL_INTRO) {
            camera.zoom += (0.65f - camera.zoom) * 0.05f; 
            camera.target.x += ((GetScreenWidth() / 2.0f) - camera.target.x) * 0.08f;
            camera.target.y += ((GetScreenHeight() / 2.0f) - camera.target.y) * 0.08f;
        } else {
            camera.zoom += (1.25f - camera.zoom) * 0.02f; 
            camera.target.x += (player.x - camera.target.x) * 0.04f;
            camera.target.y = (GetScreenHeight() / 2.0f) + 50.0f; 
            
            float visibleWidth = GetScreenWidth() / camera.zoom;
            float minX = -400.0f + (visibleWidth / 2.0f);
            float maxX = 1680.0f - (visibleWidth / 2.0f);
            
            if (camera.target.x < minX) camera.target.x = minX;
            if (camera.target.x > maxX) camera.target.x = maxX;
        }

        camera.offset = { (float)GetScreenWidth() / 2.0f, (float)GetScreenHeight() / 2.0f };

        if (cameraShakeTimer > 0) {
            camera.offset.x += GetRandomValue(-15, 15);
            camera.offset.y += GetRandomValue(-15, 15);
        }
    }
}


void Game::DrawSurvival() {
    ClearBackground(RAYWHITE);
    
    Color bgTint;
    if (currentCutscene == CutsceneType::SURVIVAL_INTRO && cutsceneTimer > 60) {
        bgTint = WHITE; 
    } else {
        bgTint = Color{ 220, 130, 80, 255 }; 
    }

    Rectangle bgSrc = { 0, 0, (float)assets.bgTex.width, (float)assets.bgTex.height };
    Rectangle bgDest = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
    DrawTexturePro(assets.bgTex, bgSrc, bgDest, {0, 0}, 0.0f, bgTint);

    BeginMode2D(camera);
        for (const auto& pad : platforms) DrawRectangleRec(pad, DARKGRAY);
        for (auto& b : bullets) b.Draw(assets);
        for (const auto& blood : bloodEffects) blood.Draw(assets);
        for (const auto& exp : explosions) exp.Draw(assets);
        for (auto& item : items) item.Draw(assets);
        for (auto& e : enemies) e.Draw(assets);
        
        // 🛠️ Optimization: หากบอสลอยสูงพ้นจอไปแล้ว ให้ข้ามการวาดรูปบอสไปเลย (โค้ดที่เพิ่งแก้ไข)
        if (isPhase3Escape && friendY > -500.0f) {
            Texture2D tex = friendRedEye ? assets.friendRedEyeTex : assets.friendTex;
            float dWidth = tex.width * friendScale;
            float dHeight = tex.height * friendScale;
            Rectangle src = { 0, 0, (float)tex.width, (float)tex.height };
            Rectangle dest = { friendX, friendY, dWidth, dHeight };
            Vector2 origin = { dWidth / 2.0f, dHeight / 2.0f }; 
            
            float bossAlpha = 1.0f - ((friendScale - 2.0f) / 6.0f) * 0.99f; 
            if (bossAlpha < 0.01f) bossAlpha = 0.01f;
            if (bossAlpha > 1.0f) bossAlpha = 1.0f;

            DrawTexturePro(tex, src, dest, origin, 0.0f, Fade(WHITE, bossAlpha));
        }

        player.Draw(assets);
    EndMode2D();

    if (screenFlashTimer > 0) {
        float alpha = (float)screenFlashTimer / 10.0f * 0.6f; 
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RED, alpha));
    }

    uiManager.DrawHUD(player);

    if (currentCutscene == CutsceneType::NONE && player.isAlive) {
        const char* waveText = TextFormat("WAVE %d", currentWave);
        int textW = MeasureText(waveText, 40);
        DrawText(waveText, GetScreenWidth()/2 - textW/2, 80, 40, RED);

        int aliveCount = 0;
        for (const auto& e : enemies) {
            if (e.state != ZombieState::DEAD) aliveCount++;
        }
        int totalRemaining = aliveCount + enemiesToSpawn;

        const char* remainText = TextFormat("ZOMBIES REMAINING: %d", totalRemaining);
        int remW = MeasureText(remainText, 20);
        DrawText(remainText, GetScreenWidth()/2 - remW/2, 125, 20, WHITE); 

        if (waveAnnounceTimer > 0) {
            float alpha = (sinf(GetTime() * 10.0f) + 1.0f) / 2.0f; 
            const char* announceText = TextFormat("WAVE %d", currentWave);
            int annW = MeasureText(announceText, 80);
            DrawText(announceText, GetScreenWidth()/2 - annW/2, GetScreenHeight()/2 - 120, 80, Fade(RED, alpha));
            
            const char* subText = "PREPARE TO FIGHT!";
            int subW = MeasureText(subText, 30);
            DrawText(subText, GetScreenWidth()/2 - subW/2, GetScreenHeight()/2 - 30, 30, Fade(WHITE, alpha));
        }
    }

    if (currentCutscene == CutsceneType::SURVIVAL_INTRO) {
        if (cutsceneTimer > 60) {
            DrawText("THE ARENA OF GOD", GetScreenWidth()/2 - MeasureText("THE ARENA OF GOD", 60)/2, GetScreenHeight()/2 - 100, 60, GOLD);
            DrawText("SURVIVE THE HORDE!", GetScreenWidth()/2 - MeasureText("SURVIVE THE HORDE!", 30)/2, GetScreenHeight()/2 - 20, 30, WHITE);
        } else {
            DrawText("LET THE SLAUGHTER BEGIN!!!", GetScreenWidth()/2 - MeasureText("LET THE SLAUGHTER BEGIN!!!", 70)/2, GetScreenHeight()/2 - 50, 70, RED);
        }
    }
}


