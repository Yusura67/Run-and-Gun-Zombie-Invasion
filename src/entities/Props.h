// Props.h
#pragma once
#include <raylib.h>
#include "core/AssetManager.h"

class Bullet {
public:
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    float speedX = 0.0f;
    float speedY = 0.0f;
    bool active = false;
    int type = 0;

    float angle = 0.0f;
    int currentFrame = 0;
    int frameCounter = 0;
    bool isHit = false;
    bool isEnemyBullet = false;

    Bullet(float startX, float startY, float dx, float dy, int bulletType, bool enemyBullet = false);

    void Update();
    void Hit();
    void Draw(const AssetManager& assets) const;
};

class Crate {
public:
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    int hp = 0;
    bool active = false;

    // Break animation state
    bool isBroken = false;
    int hitFlashTimer = 0;
    int brokenTimer = 0;
    int expFrame = 0;
    int expTimer = 0;
    float offsetTopY = 0.0f;
    float offsetBottomY = 0.0f;

    Crate(float startX, float startY);
    void Update();
    void Draw(const AssetManager& assets) const;
    Rectangle GetHitbox() const;
};

class Item {
public:
    int id = 0;
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    int type = 0; // 0 = coin, 1 = ammo, 2 = medkit
    bool active = false;
    int lifeTimer = 0;

    int currentFrame = 0;
    int frameCounter = 0;

    Item(float startX, float startY, int itemType);
    void Update();
    void Draw(const AssetManager& assets) const;
};
