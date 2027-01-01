// CombatSystems.cpp
#include "core/Game.h"
#include <cmath>
#include <cstdlib>

void Game::UpdateBullets() {
    // Check enemy fireball hits against local player
    Rectangle playerRect = { player.x, player.y, player.width, player.height };
    for (auto& b : bullets) {
        if (b.active && !b.isHit && b.isEnemyBullet) {
            Rectangle bulletRect = { b.x, b.y, b.width, b.height };
            if (CheckCollisionRecs(bulletRect, playerRect) && player.iframeTimer <= 0) {
                b.Hit();
                player.hp -= 2;
                player.targetHp = player.hp;
                player.displayHp = player.hp;
                player.iframeTimer = 20;
                PlaySound(assets.playerHurtSound);
                screenFlashTimer = 10;

                if (player.hp <= 0) {
                    player.isAlive = false;
                    player.deathCause = "INCINERATED BY FLYING DEMON";
                }
            }
        }
    }

    for (auto& b : bullets) {
        b.Update();
        if (std::abs(b.x - player.x) > 2000 || std::abs(b.y - player.y) > 2000) {
            b.active = false;
        }
    }

    // Update and prune finished explosion effects
    for (auto it = explosions.begin(); it != explosions.end(); ) {
        it->Update();
        if (!it->active) {
            it = explosions.erase(it);
        } else {
            ++it;
        }
    }

    // Update and prune finished blood effects
    for (auto it = bloodEffects.begin(); it != bloodEffects.end(); ) {
        it->Update();
        int maxFrames = static_cast<int>(assets.bloodTex[it->type].size());
        if (it->currentFrame >= maxFrames) {
            it = bloodEffects.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::UpdateEnemies() {
    Rectangle playerRect = { player.x, player.y, player.width, player.height };

    // Check victory goal collision (guarded by currentState to prevent replaying ending video)
    if (CheckCollisionRecs(playerRect, goal) && currentState != GameState::VICTORY) {
        StopMusicStream(assets.finalBossMusic);
        StopMusicStream(assets.gameplayMusic);

        bool wasFullscreen = IsWindowFullscreen();
        if (wasFullscreen) ToggleFullscreen();

        system("start /wait wmplayer \"%CD%\\assets\\ending.mp4\" /fullscreen /close");

        if (wasFullscreen) ToggleFullscreen();

        currentState = GameState::VICTORY;
        player.isWinner = true;
    }

    for (auto& e : enemies) {
        if (!e.active) continue;

        // Only the host simulates enemy AI; clients animate based on synced state
        if (isHost) {
            Player* target = &player;
            if (player2.isAlive) {
                if (!player.isAlive || std::abs(player2.x - e.x) < std::abs(player.x - e.x)) {
                    target = &player2;
                }
            }
            e.Update(*target, platforms, gravity, items, assets);
        } else if (e.state != ZombieState::DEAD) {
            e.frameCounter++;
            if (e.frameCounter >= 8) {
                e.frameCounter = 0;
                e.currentFrame++;
                int maxF = (e.state == ZombieState::WALK) ? 10 : 6;
                if (e.currentFrame >= maxF) e.currentFrame = 0;
            }
        }

        // Each peer checks melee damage against its own local player
        if (e.state == ZombieState::ATTACK) {
            Rectangle enemyRect = { e.x, e.y, e.width, e.height };
            Rectangle myRect = { player.x, player.y, player.width, player.height };
            if (CheckCollisionRecs(myRect, enemyRect) && player.iframeTimer <= 0) {
                player.hp--;
                player.iframeTimer = 45;
                PlaySound(assets.playerHurtSound);
                player.targetHp = player.hp;
                player.displayHp = player.hp;

                if (player.hp <= 0) {
                    player.isAlive = false;
                    player.deathCause = "DEVOURED BY ZOMBIES";
                }
            }
        }

        // Player bullet collisions against living enemies
        if (e.state != ZombieState::DEAD) {
            Rectangle enemyRect = { e.x, e.y, e.width, e.height };
            for (auto& b : bullets) {
                if (b.active && !b.isHit && !b.isEnemyBullet) {
                    Rectangle bulletRect = { b.x, b.y, b.width, b.height };
                    if (CheckCollisionRecs(bulletRect, enemyRect)) {
                        b.Hit();
                        if (b.type == 1) TriggerExplosion(b.x, b.y);

                        BloodEffect blood{};
                        blood.x = e.x + (e.width / 2.0f);
                        blood.y = e.y + (e.height / 2.0f);
                        blood.type = GetRandomValue(0, 4);
                        blood.facingRight = (b.speedX > 0);
                        bloodEffects.push_back(blood);

                        // Host is authoritative for HP reduction and death scoring
                        if (isHost) {
                            e.hp--;
                            PlaySound(assets.hitSound);
                            if (e.hp <= 0) {
                                player.score += 20;
                            } else {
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

void Game::UpdateItems() {
    Rectangle playerRect = { player.x, player.y, player.width, player.height };

    for (auto& item : items) {
        if (!item.active) continue;

        item.Update();

        // Non-coin items despawn after lifeTimer expires
        if (item.type != 0) {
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

            if (item.type == 0) { // Coin
                PlaySound(assets.coinPickupSound);
                player.score += 100;

                FloatingText ft{};
                ft.x = item.x;
                ft.y = item.y - 20.0f;
                ft.text = "+100";
                ft.color = GOLD;
                ft.maxLife = 60;
                ft.lifeTimer = 60;
                ft.speedY = 1.5f;
                floatingTexts.push_back(ft);
            } else if (item.type == 1) { // Ammo box
                PlaySound(assets.ammoPickupSound);
                if (player.weaponType == 0) player.reserveAmmo[0] += 15;
                else if (player.weaponType == 1) player.reserveAmmo[1] += 2;
            } else if (item.type == 2) { // Medkit
                PlaySound(assets.foodPickupSound);
                player.targetHp += 2;
                if (player.targetHp > player.maxHp) player.targetHp = player.maxHp;

                FloatingText ft{};
                ft.x = item.x;
                ft.y = item.y - 20.0f;
                ft.text = "+HP";
                ft.color = GREEN;
                ft.maxLife = 60;
                ft.lifeTimer = 60;
                ft.speedY = 1.5f;
                floatingTexts.push_back(ft);
            }
        }
    }
}

void Game::TriggerExplosion(float ex, float ey) {
    ExplosionEffect exp{};
    exp.x = ex;
    exp.y = ey;
    exp.active = true;
    explosions.push_back(exp);

    cameraShakeTimer = 20;
    PlaySound(assets.rpgExplosionSound);

    Vector2 blastCenter = { ex, ey };
    constexpr float blastRadius = 150.0f;

    // Damage enemies within blast radius
    for (auto& e : enemies) {
        if (e.active && e.state != ZombieState::DEAD) {
            Rectangle enemyRect = { e.x, e.y, e.width, e.height };
            if (CheckCollisionCircleRec(blastCenter, blastRadius, enemyRect)) {
                e.hp -= 4;
                if (e.hp <= 0) {
                    e.state = ZombieState::DEAD;
                    e.currentFrame = 0;
                    PlaySound(assets.deathSound);
                } else {
                    e.state = ZombieState::HURT;
                    e.stateTimer = 15;
                    e.currentFrame = 0;
                }
            }
        }
    }

    // Damage crates within blast radius
    for (auto& c : crates) {
        if (c.active && !c.isBroken) {
            Rectangle crateRect = { c.x, c.y, c.width, c.height };
            if (CheckCollisionCircleRec(blastCenter, blastRadius, crateRect)) {
                c.hp -= 4;
                c.hitFlashTimer = 10;

                if (c.hp <= 0 && !c.isBroken) {
                    c.isBroken = true;
                    c.brokenTimer = 60;
                    PlaySound(assets.crateBreakSound);
                    items.push_back(Item(c.x + 10, c.y + 20, GetRandomValue(0, 2)));
                }
            }
        }
    }

    // Damage boss within blast radius (respecting super-armor states)
    if (boss.active && boss.state != BossState::DEAD) {
        Rectangle bossRect = { boss.x, boss.y, boss.width, boss.height };
        if (CheckCollisionCircleRec(blastCenter, blastRadius, bossRect)) {
            boss.hp -= 3;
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
        if (!c.active) continue;

        c.Update();
        if (c.isBroken) continue;

        Rectangle crateRect = { c.x, c.y, c.width, c.height };
        for (auto& b : bullets) {
            if (b.active && !b.isHit && !b.isEnemyBullet) {
                Rectangle bulletRect = { b.x, b.y, b.width, b.height };
                if (CheckCollisionRecs(bulletRect, crateRect)) {
                    b.Hit();
                    if (b.type == 1) TriggerExplosion(b.x, b.y);

                    c.hp--;
                    c.hitFlashTimer = 10;

                    if (c.hp <= 0) {
                        c.isBroken = true;
                        c.brokenTimer = 60;
                        PlaySound(assets.crateBreakSound);
                        PlaySound(assets.crateExpSound);

                        int chance = GetRandomValue(1, 100);
                        int randType = (chance <= 60) ? 0 : (chance <= 90 ? 1 : 2);
                        items.push_back(Item(c.x + 10, c.y + 20, randType));
                    } else {
                        PlaySound(assets.crateHitSound);
                    }
                }
            }
        }
    }
}
