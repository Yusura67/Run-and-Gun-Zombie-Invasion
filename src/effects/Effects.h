// Effects.h
#pragma once
#include <raylib.h>
#include <string>
#include "core/AssetManager.h"

struct FloatingText {
    static constexpr int kFontSize = 24;
    static constexpr int kShadowOffset = 2;

    float x = 0.0f;
    float y = 0.0f;
    std::string text;
    Color color = WHITE;
    int lifeTimer = 0;
    int maxLife = 0;
    float speedY = 0.0f;

    void Update() {
        y -= speedY;
        lifeTimer--;
    }

    void Draw() const {
        if (lifeTimer <= 0 || maxLife <= 0) return;

        float alpha = static_cast<float>(lifeTimer) / static_cast<float>(maxLife);
        DrawText(text.c_str(), static_cast<int>(x) + kShadowOffset, static_cast<int>(y) + kShadowOffset, kFontSize, Fade(BLACK, alpha));
        DrawText(text.c_str(), static_cast<int>(x), static_cast<int>(y), kFontSize, Fade(color, alpha));
    }
};

struct ExplosionEffect {
    static constexpr int kFrameCount = 8;
    static constexpr int kFrameDelay = 3;
    static constexpr float kScale = 3.0f;

    float x = 0.0f;
    float y = 0.0f;
    int currentFrame = 0;
    int frameCounter = 0;
    bool active = false;

    void Update() {
        if (!active) return;

        frameCounter++;
        if (frameCounter >= kFrameDelay) {
            frameCounter = 0;
            currentFrame++;
            if (currentFrame >= kFrameCount) {
                active = false;
            }
        }
    }

    void Draw(const AssetManager& assets) const {
        if (!active || currentFrame < 0 || currentFrame >= kFrameCount) return;

        const Texture2D& tex = assets.explosionTex;
        float frameWidth = static_cast<float>(tex.width) / static_cast<float>(kFrameCount);
        float frameHeight = static_cast<float>(tex.height);

        Rectangle srcRec = { currentFrame * frameWidth, 0.0f, frameWidth, frameHeight };
        Rectangle destRec = { x, y, frameWidth * kScale, frameHeight * kScale };
        Vector2 origin = { (frameWidth * kScale) / 2.0f, (frameHeight * kScale) / 2.0f };

        DrawTexturePro(tex, srcRec, destRec, origin, 0.0f, WHITE);
    }
};

struct BloodEffect {
    static constexpr int kTypeCount = 5;
    static constexpr int kFrameDelay = 2;
    static constexpr float kScale = 1.5f;

    float x = 0.0f;
    float y = 0.0f;
    int type = 0;
    int currentFrame = 0;
    int frameCounter = 0;
    bool facingRight = true;

    void Update() {
        frameCounter++;
        if (frameCounter >= kFrameDelay) {
            frameCounter = 0;
            currentFrame++;
        }
    }

    void Draw(const AssetManager& assets) const {
        if (type < 0 || type >= kTypeCount) return;
        int maxFrames = static_cast<int>(assets.bloodTex[type].size());
        if (currentFrame < 0 || currentFrame >= maxFrames) return;

        const Texture2D& tex = assets.bloodTex[type][currentFrame];
        Rectangle srcRec = { 0.0f, 0.0f, static_cast<float>(tex.width), static_cast<float>(tex.height) };
        if (!facingRight) srcRec.width = -srcRec.width;

        Rectangle destRec = { x, y, tex.width * kScale, tex.height * kScale };
        Vector2 origin = { (tex.width * kScale) / 2.0f, (tex.height * kScale) / 2.0f };

        DrawTexturePro(tex, srcRec, destRec, origin, 0.0f, WHITE);
    }
};
