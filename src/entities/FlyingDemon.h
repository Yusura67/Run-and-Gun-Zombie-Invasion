// FlyingDemon.h
#pragma once
#include <raylib.h>
#include <vector>
#include "core/AssetManager.h"
#include "entities/Player.h"
#include "entities/Props.h"

enum class DemonState { IDLE, FLYING, ATTACK, HURT, DEAD };

class FlyingDemon {
public:
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    float speed = 0.0f;
    int hp = 0;
    int maxHp = 0;
    bool active = false;
    bool facingRight = false;

    DemonState state = DemonState::IDLE;
    int currentFrame = 0;
    int frameCounter = 0;
    int stateTimer = 0;
    int attackCooldown = 0;

    FlyingDemon(float startX, float startY);

    void Update(Player& player, std::vector<Bullet>& bullets, AssetManager& assets);
    void Draw(const AssetManager& assets) const;
};
