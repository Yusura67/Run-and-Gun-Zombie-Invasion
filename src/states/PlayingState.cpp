// PlayingState.cpp
#include "core/Game.h"
#include <cmath>

void Game::UpdatePlaying() {
    if (!player.isAlive && !gameOverSoundPlayed) {
        PlaySound(assets.gameOverSound);
        gameOverSoundPlayed = true;
    }
    
    // โค้ดปุ่ม Game Over
    if (!player.isAlive || player.isWinner) {
        if (IsKeyPressed(KEY_P)) currentState = GameState::MENU;
        if (!player.isAlive) {
            float scale = (float)GetScreenWidth() / 1280.0f;
            Rectangle btnRec = { (float)(GetScreenWidth() / 2 - (260 * scale) / 2), (float)(GetScreenHeight() / 2 + (90.0f * scale)), (float)(260 * scale), (float)(55 * scale) };
            if (CheckCollisionPointRec(GetMousePosition(), btnRec) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                currentState = GameState::MENU;
            }
        }
    }

    if (player.isAlive && !player.isWinner) {
        if (IsKeyPressed(KEY_O)) isPaused = !isPaused; 

        if (!isPaused) {
            float distToBoss = boss.x - player.x;

            // Cutscene Triggers
            if (distToBoss < 1200 && distToBoss > 600 && !boss.active && currentCutscene == CutsceneType::NONE) {
                currentCutscene = CutsceneType::WARNING;
                cutsceneTimer = 180;
                PlaySound(assets.warningSound);
            }
            else if (distToBoss <= 600 && !boss.active && currentCutscene != CutsceneType::INTRO) {
                StopSound(assets.warningSound);
                currentCutscene = CutsceneType::INTRO;
                cutsceneTimer = 150; 
                boss.state = BossState::IDLE;
                player.knockbackX = 0; 
            }
            else if (boss.hp <= boss.maxHp / 2 && !phase2Triggered && boss.active) {
                phase2Triggered = true;
                currentCutscene = CutsceneType::PHASE2;
                cutsceneTimer = 180; 
                boss.state = BossState::DEAD; 
                boss.currentFrame = 0;
                boss.frameCounter = 0;
                PlaySound(assets.bossScreamSound);

                flyingDemons.clear();
            }

            // Cutscene Updates
            if (currentCutscene == CutsceneType::AIRPLANE_DROP) {
                UpdateAirplaneIntro();
            }

            else if (currentCutscene == CutsceneType::INTRO) {
                cutsceneTimer--;
                if (cutsceneTimer <= 0) {
                    currentCutscene = CutsceneType::NONE;
                    boss.active = true; 
                    boss.state = BossState::WALK;
                    boss.currentFrame = 0;
                    boss.frameCounter = 0;

                    if (boss.hp > boss.maxHp / 2 && !phase2Triggered) {
                        flyingDemons.push_back(FlyingDemon(boss.x - 200.0f, boss.y - 150.0f));
                    }
                }
            }
            else if (currentCutscene == CutsceneType::PHASE2) {
                cutsceneTimer--;
                boss.frameCounter++;
                if (boss.frameCounter >= 12) { 
                    boss.frameCounter = 0;
                    if (boss.currentFrame < 11) boss.currentFrame++;
                }
                cameraShakeTimer = 3; 

                flyingDemons.clear(); 

                if (cutsceneTimer <= 0) {
                    currentCutscene = CutsceneType::NONE;
                    boss.state = BossState::WALK; 
                    boss.currentFrame = 0;
                    boss.frameCounter = 0;
                }
            }

            else if (currentCutscene == CutsceneType::PHASE3_INTRO) {
                UpdateBoss(); 
                cutsceneTimer--;
                
                if (friendY < boss.y - 200) friendY += 4.0f;
                camera.target.x += (friendX - camera.target.x) * 0.05f;
                camera.target.y += (friendY - camera.target.y) * 0.05f;

                if (cutsceneTimer == 180) {
                    friendRedEye = true;
                    PlaySound(assets.bossScream2Sound); 
                }
                if (friendRedEye) cameraShakeTimer = 5; 

                if (cutsceneTimer <= 0) {
                    currentCutscene = CutsceneType::NONE;
                    isPhase3Escape = true;
                    boss.active = false; 
                    
                    player.iframeTimer = 180; 
                    player.speed = 15.0f; 
                    phase3Delay = 120; 

                    platforms.clear(); enemies.clear(); crates.clear(); items.clear(); bullets.clear();

                    platforms.push_back({ player.x + 200, -1000, 100, 2000 }); 
                    float buildX = player.x + 100; 
                    while(buildX > 500) {
                        platforms.push_back({ buildX - 1000, 500, 1000, 200 }); 
                        buildX -= 1140; 
                    }
                    platforms.push_back({ -500, 500, 1000, 200 }); 
                    goal = { 0, 400, 100, 100 }; 

                    // ตั้งค่าเรียกเครื่องบินกู้ภัยทันที
                    escapePlaneState = 1;
                    escapePlaneX = player.x + 1500.0f; // มาจากด้านขวา

                    escapePlaneY = player.y - 120.0f; // ให้บินเฉียดหัวผู้เล่นเลย
                    
                    escapePlaneBaseY = goal.y - 120.0f; // ระดับความสูงตอนจอดรอที่เส้นชัย
                    escapePilotFrame = 0;
                    escapePilotTimer = 0;
                }
            }
            else {
                UpdateTimers();            
                player.UpdateMovement(platforms, gravity, jumpForce, crates);
                player.UpdateCombat(camera, bullets, assets);
                UpdateBullets();
                UpdateEnemies();            
                UpdateItems(); 
                UpdateCrates();
                UpdateBoss();

                // =================================================================
                // ระบบจัดการ Flying Demon
                // =================================================================
                
                // 1. สมอง AI ของปีศาจบินแต่ละตัว
                for (auto& fd : flyingDemons) {
                    fd.Update(player, bullets, assets);
                }

                // 2. ลอจิกเช็คกระสุนของผู้เล่น ยิงโดน Flying Demon
                for (auto& fd : flyingDemons) {
                    if (fd.state != DemonState::DEAD) {
                        Rectangle fdRect = { fd.x, fd.y, fd.width, fd.height };
                        
                        for (auto& b : bullets) {
                            // ต้องเป็นกระสุนของผู้เล่นเท่านั้น
                            if (b.active && !b.isHit && !b.isEnemyBullet) {
                                Rectangle bulletRect = { b.x, b.y, b.width, b.height };
                                
                                if (CheckCollisionRecs(bulletRect, fdRect)) {
                                    b.Hit(); // กระสุนระเบิด/แตกกระจาย
                                    if (b.type == 1) TriggerExplosion(b.x, b.y); // ถ้าเป็น RPG ให้ระเบิดวงกว้าง

                                    fd.hp--;
                                    PlaySound(assets.hitSound);

                                    if (fd.hp <= 0) {
                                        player.score += 150;
                                    } else {
                                        fd.state = DemonState::HURT;
                                        fd.stateTimer = 15;
                                        fd.currentFrame = 0;
                                    }
                                }
                            }
                        }
                    }
                }

                // 3. ระบบเก็บขยะ (Garbage Collector): ลบ active = false ออกจาก RAM
                for (auto it = flyingDemons.begin(); it != flyingDemons.end(); ) {
                    if (!it->active) {
                        it = flyingDemons.erase(it);
                    } else {
                        ++it;
                    }
                }
                // =================================================================

                if (isPhase3Escape) {
                    // =================================================================
                    // ระบบเครื่องบินมารับตอนหนีบอส (Phase 3)
                    // =================================================================
                    if (escapePlaneState > 0) {
                        // อัปเดตแอนิเมชันไฟท้ายเครื่องบิน
                        planeFireTimer++;
                        if (planeFireTimer >= 4) {
                            planeFireTimer = 0;
                            planeFireFrame++;
                            if (planeFireFrame >= 7) planeFireFrame = 0;
                        }

                        if (escapePlaneState == 1) {
                            escapePlaneX -= 30.0f; // บินสวนทางอย่างรวดเร็ว (จากขวาไปซ้าย)
                            if (escapePlaneX < goal.x - 300.0f) { // บินเลยเส้นชัยไปนิดนึงแล้ววนกลับมา
                                escapePlaneState = 2;
                                escapePlaneX = goal.x + 100.0f; // จอดรอที่เส้นชัย
                                escapePlaneY = escapePlaneBaseY;
                            }
                        } 
                        else if (escapePlaneState >= 2) {
                            // ลอยตัวรอ (Bobbing effect) ขึ้นลง
                            escapePlaneY = escapePlaneBaseY + (sinf(GetTime() * 8.0f) * 8.0f);
                        
                            if (escapePlaneState == 2) {
                                escapePilotFrame = 0;
                                // ถ้าผู้เล่นวิ่งเข้าใกล้เส้นชัย (ในระยะมองเห็น)
                                if (player.x < escapePlaneX + 900.0f) { 
                                    escapePlaneState = 3;
                                    escapePilotTimer = 0;
                                }
                            } 
                            else if (escapePlaneState == 3) {
                                // เล่นแอนิเมชันชูนิ้วโป้งต้อนรับ
                                escapePilotTimer++;
                                if (escapePilotTimer < 40) escapePilotFrame = 1; // เปลี่ยนเป็นหน้ายิ้ม
                                else escapePilotFrame = 2; // ชูนิ้วโป้งเยี่ยม!
                            }
                        }
                    }
                    // =================================================================
                        cameraShakeTimer = 2; 
                        if (phase3Delay > 0) phase3Delay--; 
                        else {
                            friendScale += 0.006f; 
                            friendX -= (player.speed * 1.15f); 
                        }

                        float fw = assets.friendTex.width * friendScale;
                        float fh = assets.friendTex.height * friendScale;
                        Rectangle friendRect = { friendX - fw/2.0f, friendY - fh/2.0f, fw, fh };
                        Rectangle playerRect = { player.x, player.y, player.width, player.height };
                    
                        if (CheckCollisionRecs(playerRect, friendRect) && player.iframeTimer <= 0) {
                            player.hp = 0; 
                            player.isAlive = false;
                            player.deathCause = "DEVOURED BY THE ABOMINATION";
                        }
                    }
                }  

                if (currentCutscene == CutsceneType::WARNING) {
                    cutsceneTimer--;
                    if (cutsceneTimer <= 0) {
                        currentCutscene = CutsceneType::NONE;
                        StopSound(assets.warningSound);
                    }
                }

                UpdateCamera();
            }
        }
    }



void Game::DrawPlaying() {
    ClearBackground(RAYWHITE);

    Color bgTint = WHITE;
    if (currentCutscene == CutsceneType::PHASE3_INTRO && friendRedEye) bgTint = DARKGRAY; 
    if (isPhase3Escape) bgTint = MAROON; 
    
    Rectangle bgSrc = { 0, 0, (float)assets.bgTex.width, (float)assets.bgTex.height };
    Rectangle bgDest = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
    DrawTexturePro(assets.bgTex, bgSrc, bgDest, {0, 0}, 0.0f, bgTint);

    // Camera Shake
    if (cameraShakeTimer > 0) {
        camera.offset.x = (GetScreenWidth() / 2.0f) + GetRandomValue(-15, 15);
        camera.offset.y = (GetScreenHeight() / 2.0f) + GetRandomValue(-15, 15);
    } else {
        camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    }

    BeginMode2D(camera);
        DrawWorld(); 
    EndMode2D();

    // Damage Flash
    if (screenFlashTimer > 0) {
        float alpha = (float)screenFlashTimer / 10.0f * 0.6f; 
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RED, alpha));
    }

    if (currentCutscene != CutsceneType::AIRPLANE_DROP) {
        uiManager.DrawHUD(player); 
    }

    if (currentCutscene == CutsceneType::WARNING) {
        if (cutsceneTimer % 20 < 10) { 
            DrawText("WARNING: DEMON KING APPROACHING!", GetScreenWidth()/2 - 380, GetScreenHeight()/2 - 150, 40, RED);
        }
    }

    // Boss HP Bar
    if (boss.active && boss.state != BossState::DEAD) {
        int barWidth = 600;
        int barHeight = 20;
        int barX = GetScreenWidth() / 2 - barWidth / 2;
        int barY = 80;

        if (boss.isEnraged) {
            int glitchX = barX + GetRandomValue(-10, 10);
            int glitchY = barY + GetRandomValue(-10, 10);
            DrawRectangle(glitchX, glitchY, barWidth, barHeight, BLACK);
            DrawRectangle(glitchX, glitchY, barWidth, barHeight, RED); 
            DrawText("FATAL ERROR: RUN FOR YOUR LIFE!!!", glitchX, glitchY - 25, 25, RED);
        } else {
            DrawRectangle(barX, barY, barWidth, barHeight, BLACK);
            float hpPercent = (float)boss.hp / (float)boss.maxHp;
            DrawRectangle(barX, barY, barWidth * hpPercent, barHeight, MAROON);
            DrawRectangleLines(barX, barY, barWidth, barHeight, GOLD); 
            DrawText("DEMON KING (RAID BOSS)", barX, barY - 25, 20, GOLD);
        }
    }
    // Phase 3 UI
    else if (isPhase3Escape) {
        int barWidth = 700; 
        int barHeight = 25;
        int barX = GetScreenWidth() / 2 - barWidth / 2;
        int barY = 80;

        int glitchX = barX + GetRandomValue(-10, 10);
        int glitchY = barY + GetRandomValue(-10, 10);
        
        DrawRectangle(glitchX, glitchY, barWidth, barHeight, BLACK);
        DrawRectangle(glitchX, glitchY, barWidth, barHeight, RED); 
        DrawRectangleLines(glitchX, glitchY, barWidth, barHeight, WHITE); 
        DrawText("God Not", glitchX + 3, glitchY - 27, 30, BLACK); 
        DrawText("God Not", glitchX, glitchY - 30, 30, RED); 

        const char* runText = "!!! RUN FOR YOUR LIFE !!!";
        int fontSize = 60;
        int textWidth = MeasureText(runText, fontSize);
        float rot = (float)GetRandomValue(-7, 7); 
        
        Vector2 textPos = { (float)(GetScreenWidth() / 2 + GetRandomValue(-15, 15)), 220.0f + GetRandomValue(-15, 15) };
        Vector2 origin = { textWidth / 2.0f, fontSize / 2.0f }; 
        Vector2 shadowPos = { textPos.x + 5, textPos.y + 5 };
        
        DrawTextPro(GetFontDefault(), runText, shadowPos, origin, rot, fontSize, 5, BLACK);
        DrawTextPro(GetFontDefault(), runText, textPos, origin, rot, fontSize, 5, RED);
    }

    if (isPaused) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.6f));
        const char* pauseText = "PAUSED";
        int textWidth = MeasureText(pauseText, 60);
        DrawText(pauseText, GetScreenWidth()/2 - textWidth/2, GetScreenHeight()/2 - 40, 60, WHITE);
        const char* resumeText = "Press [O] to Resume";
        int resumeWidth = MeasureText(resumeText, 20);
        DrawText(resumeText, GetScreenWidth()/2 - resumeWidth/2, GetScreenHeight()/2 + 40, 20, LIGHTGRAY);
    }
}


