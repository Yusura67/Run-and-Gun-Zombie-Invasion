// NetworkSync.cpp
#include "network/NetworkSync.h"
#include "core/Game.h"
#include "network/NetworkManager.h"
#include <cmath>

namespace {
    constexpr int kDefaultPort = 7777;
    constexpr int kMaxClients = 4;
}

void NetworkSync::HandleLobbyRequests(Game& game, NetworkManager& net) {
    if (game.requestHost) {
        net.CreateServer(kDefaultPort, kMaxClients);
        game.isHost = true;
        game.requestHost = false;
    }
    if (game.requestJoin) {
        net.JoinServer(game.joinIp, kDefaultPort);
        game.isHost = false;
        game.requestJoin = false;

        game.enemies.clear();
        game.items.clear();
    }
}

void NetworkSync::SyncFrame(Game& game, NetworkManager& net, size_t oldItemCount, size_t oldEnemyCount) {
    if (!net.hasOtherPlayer) {
        game.player2.isAlive = false;
        return;
    }

    net.SendPlayerSync(
        game.player.x, game.player.y, game.player.facingRight,
        game.player.rotation, game.player.weaponType,
        game.player.isMoving, game.player.isGrounded,
        game.player.currentLegFrame, game.player.isAlive,
        game.player.justShot
    );

    if (game.isHost) {
        for (size_t i = oldItemCount; i < game.items.size(); i++) {
            net.SendItemSpawn(game.items[i].x, game.items[i].y, game.items[i].type, game.items[i].id);
        }
        for (auto& z : game.enemies) {
            net.SendEnemySync(z.id, z.x, z.y, z.facingRight, z.active, z.hp, static_cast<int>(z.state), z.currentFrame);
        }
    } else {
        // Discard locally spawned items and enemies; host is authoritative
        if (game.items.size() > oldItemCount) {
            game.items.erase(game.items.begin() + oldItemCount, game.items.end());
        }
        if (game.enemies.size() > oldEnemyCount) {
            game.enemies.erase(game.enemies.begin() + oldEnemyCount, game.enemies.end());
        }

        for (const auto& netZ : net.enemiesToSync) {
            bool found = false;
            for (auto& z : game.enemies) {
                if (z.id == netZ.id) {
                    z.x = netZ.x;
                    z.y = netZ.y;
                    z.facingRight = netZ.facingRight;
                    z.active = netZ.active;
                    z.hp = netZ.hp;
                    z.state = static_cast<ZombieState>(netZ.state);
                    z.currentFrame = netZ.currentFrame;
                    found = true;
                    break;
                }
            }
            if (!found && netZ.active) {
                Enemy newZ(netZ.x, netZ.y, 2.0f);
                newZ.id = netZ.id;
                newZ.facingRight = netZ.facingRight;
                newZ.hp = netZ.hp;
                newZ.maxHp = netZ.hp;
                newZ.state = static_cast<ZombieState>(netZ.state);
                newZ.currentFrame = netZ.currentFrame;
                game.enemies.push_back(newZ);
            }
        }
        net.enemiesToSync.clear();
    }

    // Apply incoming item spawns
    for (const auto& itemData : net.itemsToSpawn) {
        Item netItem(itemData.x, itemData.y, itemData.type);
        netItem.id = itemData.id;
        game.items.push_back(netItem);
    }
    net.itemsToSpawn.clear();

    // Broadcast locally collected items
    for (int itemId : game.recentlyCollectedItems) {
        net.SendItemDestroyed(itemId);
    }
    game.recentlyCollectedItems.clear();

    // Apply remote item pickups
    for (int destroyId : net.itemsToDestroy) {
        for (auto& item : game.items) {
            if (item.id == destroyId && item.active) {
                item.active = false;

                FloatingText ft{};
                ft.maxLife = 60;
                ft.lifeTimer = 60;
                ft.speedY = 1.5f;
                ft.x = item.x;
                ft.y = item.y - 20.0f;

                if (item.type == 0) {
                    PlaySound(game.assets.coinPickupSound);
                    ft.text = "+100";
                    ft.color = GOLD;
                    ft.Update();
                    game.floatingTexts.push_back(ft);
                } else if (item.type == 2) {
                    PlaySound(game.assets.foodPickupSound);
                    ft.text = "+HP";
                    ft.color = GREEN;
                    ft.Update();
                    game.floatingTexts.push_back(ft);
                }
            }
        }
    }
    net.itemsToDestroy.clear();

    // Sync remote player transform and animation state
    game.player2.isAlive = net.otherPlayer.isAlive;
    game.player2.x = net.otherPlayer.x;
    game.player2.y = net.otherPlayer.y;
    game.player2.facingRight = net.otherPlayer.facingRight;
    game.player2.isLegFacingRight = net.otherPlayer.facingRight;
    game.player2.rotation = net.otherPlayer.rotation;
    game.player2.weaponType = net.otherPlayer.weaponType;
    game.player2.isMoving = net.otherPlayer.isMoving;
    game.player2.isGrounded = net.otherPlayer.isGrounded;
    game.player2.currentLegFrame = net.otherPlayer.currentLegFrame;

    if (game.player2.recoilAngle > 0.0f) {
        game.player2.recoilAngle -= 2.5f;
        if (game.player2.recoilAngle < 0.0f) game.player2.recoilAngle = 0.0f;
    }

    if (net.otherPlayer.justShot && game.player2.isAlive) {
        float rad = game.player2.rotation * (PI / 180.0f);
        float aimDx = std::cos(rad);
        float aimDy = std::sin(rad);
        float startX = game.player2.x + (game.player2.width / 2.0f);
        float startY = game.player2.y + (game.player2.height / 2.0f);

        if (game.player2.weaponType == 1) {
            game.bullets.push_back(Bullet(startX - 10, startY - 10, aimDx * 8.0f, aimDy * 8.0f, 1));
            game.player2.recoilAngle = 60.0f;
            PlaySound(game.assets.rpgShootSound);
        } else {
            game.bullets.push_back(Bullet(startX - 5, startY - 5, aimDx * 15.0f, aimDy * 15.0f, 0));
            game.player2.recoilAngle = 15.0f;
            game.assets.PlayShootSound();
        }
    }
}
