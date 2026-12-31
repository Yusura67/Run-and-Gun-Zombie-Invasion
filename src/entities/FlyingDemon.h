// FlyingDemon.h
#pragma once
#include <raylib.h>
#include "core/AssetManager.h"
#include "entities/Player.h"
#include "entities/Props.h"
#include <vector>

enum class DemonState { IDLE, FLYING, ATTACK, HURT, DEAD };

class FlyingDemon {
public:
    float x, y, width, height;
    float speed;
    int hp, maxHp;
    bool active;
    bool facingRight;

    DemonState state;
    int currentFrame;
    int frameCounter;
    int stateTimer;
    int attackCooldown;

    // Constructor
    FlyingDemon(float startX, float startY);

    void Update(Player& player, std::vector<Bullet>& bullets, AssetManager& assets);
    void Draw(AssetManager& assets);
};