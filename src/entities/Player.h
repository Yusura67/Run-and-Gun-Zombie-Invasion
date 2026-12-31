// Player.h
#pragma once
#include <raylib.h>
#include <string>
#include <vector>
#include "core/AssetManager.h"
#include "entities/Props.h"

class Player {
public:
    std::string deathCause;

    // Position, physics, and health
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    int hp = 0;
    int maxHp = 0;
    int targetHp = 0;
    float displayHp = 0.0f;
    int iframeTimer = 0;
    int shootCooldownTimer = 0;
    float speed = 0.0f;
    float velocityY = 0.0f;
    bool facingRight = true;
    bool isReloading = false;
    int reloadTimer = 0;
    int outOfAmmoTimer = 0;
    bool isDrinking = false;
    int currentDrinkFrame = 0;
    int drinkFrameCounter = 0;

    // Leg animation state
    bool isMoving = false;
    bool isLegFacingRight = true;
    bool isGrounded = false;
    int currentLegFrame = 0;
    int legFrameCounter = 0;

    // Weapons & ammo ([0] pistol, [1] RPG)
    int ammo[2]{};
    int maxAmmo[2]{};
    int reserveAmmo[2]{};

    bool isAlive = true;
    bool isWinner = false;
    int score = 0;
    float rotation = 0.0f;
    float recoilAngle = 0.0f;
    float knockbackX = 0.0f;
    int weaponType = 0;
    bool justShot = false;

    void Reset();
    void Draw(const AssetManager& assets) const;
    void UpdateMovement(const std::vector<Rectangle>& platforms, float gravity, float jumpForce,
                        const std::vector<Crate>& crates);
    void UpdateCombat(Camera2D camera, std::vector<Bullet>& bullets, AssetManager& assets);
};
