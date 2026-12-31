// BossSystem.cpp
#include "core/Game.h"
#include <cmath>

void Game::UpdateBoss() {
    if (!boss.active && currentCutscene != CutsceneType::INTRO && currentCutscene != CutsceneType::PHASE2 && currentCutscene != CutsceneType::PHASE3_INTRO) return;

    // 1. Boss Physics & Gravity
    boss.velocityY += gravity;
    boss.y += boss.velocityY;
    for (const auto& box : platforms) {
        bool isInsideX = (boss.x + boss.width > box.x) && (boss.x < box.x + box.width);
        bool isFallingOnTop = (boss.y + boss.height >= box.y) && (boss.y + boss.height <= box.y + boss.velocityY + 5.0f) && (boss.velocityY >= 0);
        if (isInsideX && isFallingOnTop) { 
            boss.y = box.y - boss.height; 
            boss.velocityY = 0; 
        }
    }

    // Safety Trigger: Enrage mode หากบอสตกลงไปในหลุม
    if (boss.y > 750.0f && !boss.isEnraged && boss.state != BossState::DEAD) {
        boss.isEnraged = true;
        boss.velocityY = -25.0f; 
        PlaySound(assets.bossScream2Sound); 
        cameraShakeTimer = 60; 
    }

    // 2. Boss Animation Updates
    boss.frameCounter++;
    int animSpeed = 5; 
    
    if (boss.isEnraged) animSpeed = 3; 
    else if (boss.hp <= boss.maxHp / 2) {
        if (boss.state == BossState::CLEAVE) animSpeed = 5;  
        else if (boss.state == BossState::WALK) animSpeed = 8; 
        else if (boss.state == BossState::SUMMON) animSpeed = 10; 
        else animSpeed = 6;  
    }
    
    if (currentCutscene == CutsceneType::PHASE2) animSpeed = 12;

    if (boss.frameCounter >= animSpeed) {
        boss.frameCounter = 0;
        boss.currentFrame++;
    }

    // 3. Boss State Machine Updates
    if (boss.state == BossState::WALK) {
        if (boss.currentFrame >= (int)assets.bossWalkTex.size()) boss.currentFrame = 0;
        if ((boss.currentFrame == 0 || boss.currentFrame == 6) && boss.frameCounter == 0) { 
            PlaySound(assets.bossWalkSound);
            if (boss.hp <= boss.maxHp / 2 || boss.isEnraged) cameraShakeTimer = 12; 
        }
    }
    else if (boss.state == BossState::TAKE_HIT) {
        float pushSpeed = (boss.hp <= boss.maxHp / 2) ? 0.2f : (boss.speed * 0.3f);
        float distX = player.x - boss.x;
        boss.x += (distX > 0) ? pushSpeed : -pushSpeed;

        if (boss.currentFrame >= (int)assets.bossTakeHitTex.size()) {
            boss.state = BossState::WALK;
            boss.currentFrame = 0;
        }
    }
    else if (boss.state == BossState::CLEAVE) {
        if (boss.currentFrame == 8 && boss.frameCounter == 0) PlaySound(assets.bossCleaveSound);

        if (boss.currentFrame == 10 && boss.frameCounter == 0) {
            float reachFront = (boss.hp <= boss.maxHp / 2) ? 250.0f : 120.0f; 
            float reachBack  = (boss.hp <= boss.maxHp / 2) ? 100.0f : 50.0f;   
            
            if (boss.isEnraged) reachFront = 500.0f; 

            Rectangle bossAttackArea;
            if (boss.facingRight) bossAttackArea = { boss.x - reachBack, boss.y, reachBack + boss.width + reachFront, boss.height };
            else bossAttackArea = { boss.x - reachFront, boss.y, reachFront + boss.width + reachBack, boss.height };
            
            Rectangle playerRect = { player.x, player.y, player.width, player.height };
            
            // Damage handling
            if (CheckCollisionRecs(bossAttackArea, playerRect) && player.iframeTimer <= 0) {
                int damage = (boss.hp <= boss.maxHp / 2) ? 5 : 2;
                if (boss.isEnraged) damage = 10; 
                
                player.hp -= damage; 
                player.targetHp = player.hp;
                player.displayHp = player.hp;
                player.iframeTimer = 20; 
                PlaySound(assets.playerHurtSound); 
                
                cameraShakeTimer = 15; screenFlashTimer = 10; 
                player.velocityY = -6.0f; 
                if (player.x < boss.x) player.knockbackX = -18.0f; else player.knockbackX = 18.0f;                    

                if (player.hp <= 0) {
                player.isAlive = false;
                player.deathCause = "SLAIN BY DEMON KING";
                }
            }
        }
        if (boss.currentFrame >= (int)assets.bossCleaveTex.size()) {
            boss.state = BossState::WALK;
            boss.currentFrame = 0;
            boss.attackCooldownTimer = (boss.isEnraged) ? 10 : 90; 
        }
    }
    else if (boss.state == BossState::SUMMON) {
        cameraShakeTimer = 5; 
        if (boss.currentFrame == 0 && boss.frameCounter == 1) PlaySound(assets.bossScream2Sound); 
        if (boss.currentFrame == 8 && boss.frameCounter == 1) {
            enemies.push_back(Enemy(boss.x - 400, 450, 2.8f));
            enemies.push_back(Enemy(boss.x + 400, 450, 2.8f));
        }
        if (boss.currentFrame >= 16) {
            boss.state = BossState::WALK; boss.currentFrame = 0; boss.stateTimer = 0; 
        }
    }
    else if (boss.state == BossState::DEAD) {
        if (!isPhase3Escape && currentCutscene != CutsceneType::PHASE3_INTRO) {
            // Cutscene Transition Trigger
            if (boss.currentFrame >= 8) {
                currentCutscene = CutsceneType::PHASE3_INTRO;
                cutsceneTimer = 360; 
                
                friendX = player.x + 250.0f; 
                friendY = -500; 
                friendScale = 1.0f;
                friendRedEye = false;
            }
        }
        else if (currentCutscene == CutsceneType::PHASE3_INTRO) {
            if (!friendRedEye) {
                // Loop animation indices 8 and 9
                if (boss.currentFrame > 9 || boss.currentFrame < 8) boss.currentFrame = 8;
                if (boss.frameCounter == 0) boss.currentFrame = (boss.currentFrame == 8) ? 9 : 8;
            } else {
                // Continue death animation
                if (boss.currentFrame >= (int)assets.bossDeathTex.size() - 1) {
                    boss.currentFrame = (int)assets.bossDeathTex.size() - 1; 
                }
            }
        }
        return; 
    }

    // 4. Boss AI Decision Making
    if (currentCutscene == CutsceneType::NONE && boss.state != BossState::CLEAVE && boss.state != BossState::TAKE_HIT && boss.state != BossState::DEAD && boss.state != BossState::SUMMON) {
        
        if (boss.attackCooldownTimer > 0) boss.attackCooldownTimer--;
        float distX = player.x - boss.x;
        boss.facingRight = (distX > 0); 

        float attackRange = (boss.hp <= boss.maxHp / 2) ? 240.0f : 100.0f;
        if (boss.isEnraged) attackRange = 400.0f; 

        if (abs(distX) <= attackRange && boss.attackCooldownTimer <= 0) {
            boss.state = BossState::CLEAVE; boss.currentFrame = 0; boss.frameCounter = 0;
        } 
        else {
            if (boss.isEnraged) {
                boss.state = BossState::WALK;
                float rushSpeed = 8.0f; 
                boss.x += (distX > 0) ? rushSpeed : -rushSpeed;
            }
            else if (boss.hp > boss.maxHp / 2) { 
                boss.stateTimer++; 
                if (boss.stateTimer < 180) {
                    boss.state = BossState::WALK; boss.x += (distX > 0) ? boss.speed : -boss.speed;
                }
                else if (boss.stateTimer >= 180 && boss.stateTimer < 240) boss.state = BossState::IDLE;
                else if (boss.stateTimer >= 240 && boss.stateTimer < 330) {
                    boss.state = BossState::WALK; float rushSpeed = boss.speed * 3.0f; boss.x += (distX > 0) ? rushSpeed : -rushSpeed;
                } else boss.stateTimer = 0;
            } 
            else {
                boss.stateTimer++; 
                if (boss.stateTimer >= 480) {
                    boss.state = BossState::SUMMON; boss.currentFrame = 0; boss.frameCounter = 0;
                } else {
                    boss.state = BossState::WALK; float currentSpeed = 0.7f; boss.x += (distX > 0) ? currentSpeed : -currentSpeed;
                }
            }
        }
    }

    // 5. Boss Collision with Bullets
    Rectangle bossRect = { boss.x, boss.y, boss.width, boss.height };
    for (auto& b : bullets) {
        if (b.active && !b.isHit && !b.isEnemyBullet) {
            Rectangle bulletRect = { b.x, b.y, b.width, b.height };
            if (CheckCollisionRecs(bulletRect, bossRect)) {
                b.Hit();
                if (b.type == 1) TriggerExplosion(b.x, b.y);
                
                if (boss.isEnraged) {
                    PlaySound(assets.crateHitSound); 
                    continue; 
                }

                // ==========================================
                bool isDashingPhase1 = (boss.hp > boss.maxHp / 2) && (boss.stateTimer >= 240 && boss.stateTimer < 330);

                if (boss.state == BossState::CLEAVE || boss.state == BossState::SUMMON || isDashingPhase1) {
                    boss.hp--;
                    PlaySound(assets.ironBodySound);
                } 
                else {
                    boss.hp--; 
                    PlaySound(assets.hitSound);
                
                    if (boss.hp > 0) {
                        boss.state = BossState::TAKE_HIT;
                        boss.currentFrame = 0;
                    }
                }
            // ==========================================

                if (boss.hp <= 0) {
                    player.score += 500;
                    boss.state = BossState::DEAD; 
                    boss.currentFrame = 0; 
                    boss.frameCounter = 0; 
                    PlaySound(assets.deathSound);

                    // Cinematic Shockwave Trigger
                    screenFlashTimer = 20; 
                    cameraShakeTimer = 30;
                    
                    player.velocityY = -15.0f; 
                    
                    if (player.x > boss.x) {
                        player.knockbackX = -50.0f; 
                    } else {
                        player.knockbackX = -20.0f; 
                    }
                }
            }
        }
    }

    // 6. Supply Drop System
    if (boss.active && boss.state != BossState::DEAD && !boss.isEnraged) {
        supplyDropTimer++;
        
        if (supplyDropTimer >= 420) {
            supplyDropTimer = 0; 
            
            float dropX = player.x + (GetRandomValue(0, 1) == 0 ? GetRandomValue(-300, -150) : GetRandomValue(150, 300));
            
            if (dropX < 6200) dropX = 6200;
            if (dropX > 9400) dropX = 9400;

            items.push_back(Item(dropX, 460, 1)); 
            
            PlaySound(assets.reloadSound);
        }
    }

    // ระบบกำจัดขยะ (Garbage Collector): ลบซอมบี้ที่ active = false ออกจาก RAM
    for (auto it = enemies.begin(); it != enemies.end(); ) {
        if (!it->active) {
            it = enemies.erase(it); // ลบออกจาก Vector ถาวร
        } else {
            ++it;
        }
    }
}

