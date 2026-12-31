// CombatSystems.cpp
#include "core/Game.h"
#include <cmath>
#include <cstdlib>

void Game::UpdateBullets() {
    // เช็คลูกไฟศัตรูพุ่งชนผู้เล่น Of Flying Demon.
    Rectangle playerRect = { player.x, player.y, player.width, player.height };
    for (auto& b : bullets) {
        if (b.active && !b.isHit && b.isEnemyBullet) {
            Rectangle bulletRect = { b.x, b.y, b.width, b.height };
            
            if (CheckCollisionRecs(bulletRect, playerRect) && player.iframeTimer <= 0) {
                b.Hit(); // ลูกไฟระเบิดหายไป
                
                player.hp -= 2; // โดนลูกไฟเผา หักเลือด 2 หน่วย
                player.targetHp = player.hp;
                player.displayHp = player.hp;
                player.iframeTimer = 20; // ติดสถานะอมตะแป๊บนึง
                PlaySound(assets.playerHurtSound);
                
                screenFlashTimer = 10; // จอกระพริบสีแดง
                
                if (player.hp <= 0) {
                    player.isAlive = false;
                    player.deathCause = "INCINERATED BY FLYING DEMON"; // สาเหตุการตาย
                }
            }
        }
    }
    for (auto& b : bullets) {
        b.Update(); // ให้กระสุนจัดการตัวเอง
        if (std::abs(b.x - player.x) > 2000 || std::abs(b.y - player.y) > 2000) {
            b.active = false; // ถ้ายิงออกไปไกลมาก เคลียร์ทิ้ง
        }
    }

    // อัปเดตแอนิเมชันขยายวงระเบิด
    for (auto it = explosions.begin(); it != explosions.end(); ) {
        it->Update(); 
        if (!it->active) { 
            it = explosions.erase(it); // ลบออกจาก RAM เมื่อเล่นแอนิเมชันจบ
        } else {
            ++it;
        }
    }
    // อัปเดตและลบเอฟเฟคเลือด
    for (auto it = bloodEffects.begin(); it != bloodEffects.end(); ) {
        it->Update();
        int maxFrames = assets.bloodTex[it->type].size();
        
        if (it->currentFrame >= maxFrames) {
            it = bloodEffects.erase(it); 
        } else {
            ++it;
        }
    }
}

void Game::UpdateEnemies() {
    Rectangle playerRect = { player.x, player.y, player.width, player.height };
    
    // เช็คว่าชนเส้นชัย และต้องยังไม่เข้าสถานะ VICTORY ป้องกันวิดีโอรันซ้ำ
    if (CheckCollisionRecs(playerRect, goal) && currentState != GameState::VICTORY) {
        
        // หยุดเพลงเกมที่กำลังเล่นอยู่
        StopMusicStream(assets.finalBossMusic);
        StopMusicStream(assets.gameplayMusic);
        
        // เช็คว่าเปิด Fullscreen อยู่ไหม ถ้าเปิดอยู่ให้พักจอไว้ก่อนr
        bool wasFullscreen = IsWindowFullscreen(); 
        if (wasFullscreen) ToggleFullscreen(); 

        // รันวิดีโอฉากจบ ระบบแช่แข็งเกมเพลย์
        system("start /wait wmplayer \"%CD%\\assets\\ending.mp4\" /fullscreen /close");
        
        // คืนค่าจอ Fullscreen ถ้าเปิดไว้
        if (wasFullscreen) ToggleFullscreen(); 

        // เปลี่ยนหน้าจอเข้าสู่ UI สรุปคะแนน
        currentState = GameState::VICTORY;
        player.isWinner = true; // อัปเดตสถานะให้ผู้เล่นชนะ
    }

    for (auto& e : enemies) {
        if (e.active) {
            // ให้ Host รัน AI ซอมบี้เท่านั้น ส่วน Client ให้รอรับพิกัดอย่างเดียว
            if (isHost) {
                Player* target = &player;
                if (player2.isAlive) {
                    // ถ้า Host ตายแล้ว หรือ Client ยืนอยู่ใกล้ซอมบี้มากกว่า ให้ล็อคเป้าไปที่ Client
                    if (!player.isAlive || std::abs(player2.x - e.x) < std::abs(player.x - e.x)) {
                        target = &player2;
                    }
                }
                e.Update(*target, platforms, gravity, items, assets);
            } else {
                if (e.state != ZombieState::DEAD) {
                    e.frameCounter++;
                    if (e.frameCounter >= 8) { 
                        e.frameCounter = 0; e.currentFrame++;
                        int maxF = (e.state == ZombieState::WALK) ? 10 : 6; 
                        if (e.currentFrame >= maxF) e.currentFrame = 0; 
                    }
                }
            }

            // =======================================================
            // [ระบบรับความเสียหาย]: ผู้เล่นแต่ละเครื่องเช็คโดนกัดด้วยตัวเอง
            // =======================================================
            if (e.state == ZombieState::ATTACK) {
                Rectangle enemyRect = { e.x, e.y, e.width, e.height };
                Rectangle myRect = { player.x, player.y, player.width, player.height };
                    
                // ถ้าซอมบี้กำลังกัด และสัมผัสโดนตัว
                if (CheckCollisionRecs(myRect, enemyRect) && player.iframeTimer <= 0) {
                    player.hp--; 
                    player.iframeTimer = 45; // ติดอมตะกระพริบแดงแป๊บนึง
                    PlaySound(assets.playerHurtSound);
                        
                    player.targetHp = player.hp; 
                    player.displayHp = player.hp;

                    if (player.hp <= 0) { 
                        player.isAlive = false; 
                        player.deathCause = "DEVOURED BY ZOMBIES"; 
                    }
                }
            }

            // ลอจิกกระสุนชนซอมบี้
            if (e.state != ZombieState::DEAD) {
                Rectangle enemyRect = { e.x, e.y, e.width, e.height };
                for (auto& b : bullets) {
                    if (b.active && !b.isHit && !b.isEnemyBullet) { 
                        Rectangle bulletRect = { b.x, b.y, b.width, b.height };
                        if (CheckCollisionRecs(bulletRect, enemyRect)) {
                            b.Hit();
                            if (b.type == 1) TriggerExplosion(b.x, b.y);

                            // เอฟเฟกต์เลือดให้ทำงานอิสระทั้ง 2 จอ
                            BloodEffect blood;
                            blood.x = e.x + (e.width / 2.0f); 
                            blood.y = e.y + (e.height / 2.0f);
                            blood.type = GetRandomValue(0, 4); 
                            blood.currentFrame = 0;
                            blood.frameCounter = 0;
                            blood.facingRight = (b.speedX > 0); 
                            bloodEffects.push_back(blood);

                            // ให้ Host เป็นคนหักเลือดและตัดสินความตายเท่านั้น
                            if (isHost) {
                                e.hp--; 
                                PlaySound(assets.hitSound); 

                                if (e.hp <= 0) player.score += 20;
                                
                                if (e.hp > 0) {
                                    e.state = ZombieState::HURT;
                                    e.stateTimer = 15; 
                                    e.currentFrame = 0;
                                }
                            } else {
                                PlaySound(assets.hitSound);
                            }
                        }
                    }
                }
            }
        }
    }
}


void Game::UpdateItems() {
    Rectangle playerRect = { player.x, player.y, player.width, player.height };

    for (auto& item : items) {
        if (item.active) {
            item.Update();
            // Lifetime Management
            if (item.type != 0) { // ถ้าไม่ใช่เหรียญ (ปืนพก/ยา ค่อยลดเวลา)
                item.lifeTimer--;
                if (item.lifeTimer <= 0) {
                    item.active = false; 
                    continue; 
                }
            }

            Rectangle itemRect = { item.x, item.y, item.width, item.height };
            if (CheckCollisionRecs(playerRect, itemRect)) {
                item.active = false;

                recentlyCollectedItems.push_back(item.id);
                
                if (item.type == 0) { // [0] สมบัติ (เหรียญ)
                    PlaySound(assets.coinPickupSound); 
                    player.score += 100;

                    // ระบบสร้างตัวหนังสือลอย
                    FloatingText ft;
                    ft.x = item.x;
                    ft.y = item.y - 20.0f; // ให้ลอยสูงกว่าเหรียญนิดนึง
                    ft.text = "+100";      // ข้อความที่จะโชว์
                    ft.color = GOLD;       // สี
                    ft.maxLife = 60;       // (60 เฟรม = 1 วินาที)
                    ft.lifeTimer = 60;
                    ft.speedY = 1.5f;      // ความเร็วในการลอยขึ้น
                    floatingTexts.push_back(ft);
                }
                else if (item.type == 1) { // [1] กล่องกระสุน
                    PlaySound(assets.ammoPickupSound); 
                    if (player.weaponType == 0) {
                        player.reserveAmmo[0] += 15; // ปืนพกได้ 15 นัด
                    } else if (player.weaponType == 1) {
                        player.reserveAmmo[1] += 2;  // RPG ได้ 2 นัด
                    }
                }
                else if (item.type == 2) { // [2] ยาพยาบาล
                    PlaySound(assets.foodPickupSound);
                    player.targetHp += 2;
                    if (player.targetHp > player.maxHp) player.targetHp = player.maxHp;

                    // โค้ดสร้างตัวหนังสือลอย
                    FloatingText ft;
                    ft.x = item.x;
                    ft.y = item.y - 20.0f; // ให้ลอยสูงกว่าเหรียญนิดนึง
                    ft.text = "+HP";      // ข้อความที่จะโชว์
                    ft.color = GREEN;       // สี
                    ft.maxLife = 60;       // (60 เฟรม = 1 วินาที)
                    ft.lifeTimer = 60;
                    ft.speedY = 1.5f;      // ความเร็วในการลอยขึ้น
                    floatingTexts.push_back(ft);
                }
            }
        }
    }
}

void Game::TriggerExplosion(float ex, float ey) {
    // 1. สร้างภาพแอนิเมชันระเบิด
    ExplosionEffect exp;
    exp.x = ex;
    exp.y = ey;
    exp.currentFrame = 0; 
    exp.frameCounter = 0;
    exp.active = true;
    explosions.push_back(exp);
    
    // 2. เอฟเฟกต์สะเทือน
    cameraShakeTimer = 20;
    PlaySound(assets.rpgExplosionSound);

    // 3. กวาดล้างศัตรูในรัศมี
    Vector2 blastCenter = { ex, ey };
    float blastRadius = 150.0f;

    // โดนซอมบี้
    for (auto& e : enemies) {
        if (e.active && e.state != ZombieState::DEAD) {
            Rectangle enemyRect = { e.x, e.y, e.width, e.height };
            if (CheckCollisionCircleRec(blastCenter, blastRadius, enemyRect)) {
                e.hp -= 4; // ดาเมจ RPG แรงกว่าปืนพก 4 เท่า
                if (e.hp <= 0) { e.state = ZombieState::DEAD; e.currentFrame = 0; PlaySound(assets.deathSound); }
                else { e.state = ZombieState::HURT; e.stateTimer = 15; e.currentFrame = 0; }
            }
        }
    }

    // โดนกล่องไม้
    for (auto& c : crates) {
        if (c.active && !c.isBroken) {
            Rectangle crateRect = { c.x, c.y, c.width, c.height };
            if (CheckCollisionCircleRec(blastCenter, blastRadius, crateRect)) {
                c.hp -= 4; 
                c.hitFlashTimer = 10; // กระพริบแดง

                if (c.hp <= 0 && !c.isBroken) {
                    c.isBroken = true;
                    c.brokenTimer = 60;
                    PlaySound(assets.crateBreakSound);
                    items.push_back(Item(c.x + 10, c.y + 20, GetRandomValue(0, 2))); // สุ่มของดรอป
                }
            }
        }
    }

    // โดนบอส
    if (boss.active && boss.state != BossState::DEAD) {
        Rectangle bossRect = { boss.x, boss.y, boss.width, boss.height };
        if (CheckCollisionCircleRec(blastCenter, blastRadius, bossRect)) {
            boss.hp -= 3; // หักเลือดบอส
            
            // เช็ค Super Armor
            bool isDashingPhase1 = (boss.hp > boss.maxHp / 2) && (boss.stateTimer >= 240 && boss.stateTimer < 330);
            if (boss.isEnraged || boss.state == BossState::CLEAVE || boss.state == BossState::SUMMON || isDashingPhase1) {
                PlaySound(assets.ironBodySound);
            } else if (boss.hp > 0) {
                boss.state = BossState::TAKE_HIT;
                boss.currentFrame = 0;
            }
        }
    }
}

void Game::UpdateCrates() {
    for (auto& c : crates) {
        if (c.active) {
            c.Update(); // อัปเดตแอนิเมชันทุกเฟรม

            if (c.isBroken) continue; // ถ้ากล่องพังไปแล้ว ให้กระสุนทะลุผ่านไป

            Rectangle crateRect = { c.x, c.y, c.width, c.height };

            for (auto& b : bullets) {
                if (b.active && !b.isHit && !b.isEnemyBullet) {
                    Rectangle bulletRect = { b.x, b.y, b.width, b.height };
                    
                    if (CheckCollisionRecs(bulletRect, crateRect)) {
                        b.Hit();
                        if (b.type == 1) TriggerExplosion(b.x, b.y);
                        
                        c.hp--;          
                        c.hitFlashTimer = 10; // สั่งให้กระพริบแดง 10 เฟรม

                        if (c.hp <= 0 && !c.isBroken) {
                            c.isBroken = true; 
                            c.brokenTimer = 60; // สั่งให้เล่นแอนิเมชันแตก 1 วินาที (60 เฟรม)
                            PlaySound(assets.crateBreakSound); 
                            PlaySound(assets.crateExpSound); 
                            
                            // สุ่มไอเทมกระเด็นออกมาทันทีที่แตก
                            int randType = 0; 
                            int chance = GetRandomValue(1, 100);
                            if (chance <= 60) randType = 0; 
                            else if (chance <= 90) randType = 1; 
                            else randType = 2; 
                            
                            items.push_back(Item(c.x + 10, c.y + 20, randType));
                        } else {
                            PlaySound(assets.crateHitSound); 
                        }
                    }
                }
            }
        }
    }
}

// =================================================================
// หมวด UPDATE: ลอจิกการคำนวณแต่ละหน้าจอ
// =================================================================

