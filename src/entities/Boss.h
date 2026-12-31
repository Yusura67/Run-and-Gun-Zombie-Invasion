// Boss.h
#pragma once
#include <raylib.h>
#include "core/AssetManager.h"

enum class BossState {
    IDLE,
    WALK,
    CLEAVE,
    TAKE_HIT,
    DEAD,
    SUMMON
};

class Boss {
public:
    float x = 0.0f;
    float y = 0.0f;
    float width = 0.0f;
    float height = 0.0f;
    float speed = 0.0f;
    float velocityY = 0.0f;

    int hp = 0;
    int maxHp = 0;
    bool active = false;
    bool facingRight = false;
    BossState state = BossState::IDLE;

    // Animation state
    int currentFrame = 0;
    int frameCounter = 0;

    // Combat state
    int attackCooldownTimer = 0;
    int stateTimer = 0;
    bool isEnraged = false;

    Boss();
    void Draw(const AssetManager& assets, bool isPhase2Cutscene, int cutsceneTimer) const;
};
