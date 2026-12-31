// Enemy.h
#pragma once
#include <raylib.h>
#include <vector>
#include "core/AssetManager.h"

class Player;
class Item;

enum class ZombieState { IDLE, WALK, ATTACK, HURT, DEAD };

class Enemy {
public:
    int id = 0;
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    bool active = false;
    float speed = 0.0f;
    bool facingRight = false;
    float velocityY = 0.0f;

    int currentFrame = 0;
    int frameCounter = 0;
    int hp = 0;
    int maxHp = 0;
    int attackCooldownTimer = 0;
    ZombieState state = ZombieState::IDLE;
    int stateTimer = 0;

    Enemy(float startX, float startY, float moveSpeed);

    void Draw(const AssetManager& assets) const;
    void Update(Player& player, const std::vector<Rectangle>& platforms, float gravity,
                std::vector<Item>& items, AssetManager& assets);
};
