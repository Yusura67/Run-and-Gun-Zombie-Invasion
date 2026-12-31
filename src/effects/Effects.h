// Effects.h
#pragma once
#include <raylib.h>
#include <string>
#include "core/AssetManager.h"

// =========================================================
// ระบบเอฟเฟคตัวหนังสือลอย (Floating Text)
// =========================================================
struct FloatingText {
    float x, y;
    std::string text;
    Color color;
    int lifeTimer;
    int maxLife;
    float speedY;

    void Update() {
        y -= speedY; // ลอยขึ้นทีละนิด
        lifeTimer--; // ลดเวลาลงเรื่อยๆ
    }

    void Draw() const {
        if (lifeTimer <= 0) return;

        // คำนวณความจาง (Alpha) ตัวหนังสือจะค่อยๆ จางลงตอนใกล้หมดเวลา
        float alpha = (float)lifeTimer / (float)maxLife;
        Color drawColor = Fade(color, alpha);
        Color shadowColor = Fade(BLACK, alpha);

        // วาดเงาสีดำให้ตัวหนังสือ เพื่อให้อ่านง่ายเวลาฉากหลังสว่าง
        DrawText(text.c_str(), (int)x + 2, (int)y + 2, 24, shadowColor);
        // วาดตัวหนังสือจริง
        DrawText(text.c_str(), (int)x, (int)y, 24, drawColor);
    }
};

// =========================================================
// ระบบระเบิด (Explosion System)
// =========================================================
struct ExplosionEffect {
    float x, y;
    int currentFrame;   // เฟรมปัจจุบัน (0 ถึง 7)
    int frameCounter;   // ตัวนับเวลาเล่นแอนิเมชัน
    bool active;        // สถานะทำงาน

    // ฟังก์ชันอัปเดตแอนิเมชัน
    void Update() {
        if (!active) return;

        frameCounter++;
        if (frameCounter >= 3) {
            frameCounter = 0;
            currentFrame++;
            if (currentFrame >= 8) {
                active = false;
            }
        }
    }

    void Draw(AssetManager& assets) const {
        if (!active || currentFrame >= 8) return;

        Texture2D tex = assets.explosionTex; // ดึงรูประเบิดมา

        // คำนวณตัดแบ่ง 8 ช่องแนวนอน
        float frameWidth = (float)tex.width / 8.0f;
        float frameHeight = (float)tex.height;

        // เลื่อนกรอบ srcRec ไปตามเฟรมปัจจุบัน
        Rectangle srcRec = { currentFrame * frameWidth, 0, frameWidth, frameHeight };

        // ตั้งค่าขนาดระเบิดในเกม
        float scale = 3.0f; // ขนาดความใหญ่ของ effect ระเบิด
        Rectangle destRec = { x, y, frameWidth * scale, frameHeight * scale };

        // ให้จุดหมุนอยู่ตรงกลางรูป
        Vector2 origin = { (frameWidth * scale) / 2.0f, (frameHeight * scale) / 2.0f };

        // วาดระเบิด
        DrawTexturePro(tex, srcRec, destRec, origin, 0.0f, WHITE);
    }
};

// =========================================================
// ระบบเอฟเฟคเลือด
// =========================================================
struct BloodEffect {
    float x, y;
    int type;
    int currentFrame;
    int frameCounter;
    bool facingRight;

    void Update() {
        frameCounter++;
        if (frameCounter >= 2) {
            frameCounter = 0;
            currentFrame++;
        }
    }

    void Draw(AssetManager& assets) const {
        int maxFrames = assets.bloodTex[type].size(); // เช็คว่าเลือด type นี้มีกี่รูป
        if (currentFrame >= maxFrames) return;

        Texture2D tex = assets.bloodTex[type][currentFrame];

        Rectangle srcRec = { 0, 0, (float)tex.width, (float)tex.height };
        if (!facingRight) srcRec.width = -srcRec.width;

        float scale = 1.5f; // ปรับขนาดความอลังการของเลือด
        Rectangle destRec = { x, y, tex.width * scale, tex.height * scale };
        Vector2 origin = { (tex.width * scale) / 2.0f, (tex.height * scale) / 2.0f };

        DrawTexturePro(tex, srcRec, destRec, origin, 0.0f, WHITE);
    }
};
