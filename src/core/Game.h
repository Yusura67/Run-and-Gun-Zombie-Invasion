// Game.h
#pragma once
#include <raylib.h>
#include <vector>
#include <string>
#include <cstdio>

#include "entities/Player.h"
#include "entities/Enemy.h"
#include "entities/Props.h"
#include "entities/Boss.h"
#include "entities/FlyingDemon.h"
#include "ui/UIManager.h"
#include "core/AssetManager.h"
#include "effects/Effects.h"

class Game {
public:
    Game();
    void Init();
    void Reset();
    void Update();
    void Draw();
    bool ShouldClose() const;
    void Close();

    Player player;
    Player player2;

    std::vector<Bullet> bullets;
    std::vector<Item> items;
    AssetManager assets;
    bool isHost = true;

    std::vector<int> recentlyCollectedItems;

    std::vector<FloatingText> floatingTexts;

    // =========================================================
    // ตัวแปรของเอนจิ้นและวัตถุในเกม (Engine & Entities)
    // =========================================================
    std::vector<Enemy> enemies;
    std::vector<Crate> crates;

    Boss boss;

    std::vector<Rectangle> platforms;
    std::vector<FlyingDemon> flyingDemons;
    Rectangle goal;
    Camera2D camera;
    UIManager uiManager;
    
    // =========================================================
    // ระบบ Lobby ออนไลน์
    // =========================================================
    bool requestHost = false;
    bool requestJoin = false;
    std::string joinIp = "127.0.0.1";
    bool typingIp = false;

private:
    // =========================================================
    // ตัวแปรระบบ
    // =========================================================
    int cameraShakeTimer = 0;
    int screenFlashTimer = 0;
    int supplyDropTimer = 0;
    int phase3Delay = 0;
    int splashTimer = 0;
    bool isPaused = false;
    bool gameOverSoundPlayed = false;

    // ตัวแปรควบคุมคัดซีนเครื่องบิน
    float airplaneX, airplaneY;
    int airplanePhase; // 0 = บินลง, 1 = ปล่อยคน, 2 = ชูนิ้วโป้ง, 3 = บินหนี
    int pilotFrame;
    int pilotTimer;
    int planeFireFrame;
    int planeFireTimer;

    // =========================================================
    // ระบบควบคุมสถานะเกม (Game State)
    // =========================================================
    enum class GameState {
        SPLASH,
        MENU,
        PLAYING,
        CREDITS,
        VICTORY,
        STORY,
        SURVIVAL,
        LOBBY
    };
    GameState currentState; // เก็บสถานะว่าอยู่หน้าเมนูหรือหน้าเล่นเกม

    std::vector<ExplosionEffect> explosions;
    std::vector<BloodEffect> bloodEffects;

    // =========================================================
    // ระบบหน้าเนื้อเรื่อง (Story Screen)
    // =========================================================
    Texture2D storyTex;
    Rectangle btnReplayVideo; // พื้นที่ปุ่มกดดูวิดีโอ
    Rectangle btnStartGame;   // พื้นที่ปุ่มเข้าสู่เมนูหลัก

    Rectangle btnGoToStory; // พื้นที่ปุ่มเข้าสู่หน้าเนื้อเรื่อง

    // =========================================================
    // ค่าคงที่ของฟิสิกส์ระบบเกม (Constants)
    // =========================================================
    const int screenWidth = 1600;
    const int screenHeight = 900;
    const float gravity = 0.5f;
    const float jumpForce = -10.0f;

    // =========================================================
    // ระบบควบคุมคัตซีน (Cutscene System)
    // =========================================================
    enum class CutsceneType { NONE, WARNING, INTRO, PHASE2, PHASE3_INTRO, SURVIVAL_INTRO, AIRPLANE_DROP };
    CutsceneType currentCutscene = CutsceneType::NONE;
    int cutsceneTimer = 0;
    bool phase2Triggered = false;

    bool isPhase3Escape = false;
    float friendX, friendY, friendScale;
    bool friendRedEye;

    // =========================================================
    // ตัวแปรระบบเครื่องบินกู้ภัย (Phase 3 Escape)
    // =========================================================
    float escapePlaneX, escapePlaneY;
    float escapePlaneBaseY; 
    int escapePlaneState; // 0 = ว่าง, 1 = บินโฉบไปรอ, 2 = จอดรอที่เส้นชัย, 3 = เห็นผู้เล่นแล้วเล่นอนิเมชัน
    int escapePilotFrame;
    int escapePilotTimer;

    // =========================================================
    // ตัวแปรระบบ Survival Wave
    // =========================================================
    int currentWave = 0;
    int enemiesRemaining = 0;
    int enemiesToSpawn = 0;
    int waveSpawnTimer = 0;
    int waveAnnounceTimer = 0;

    // =========================================================
    // ฟังก์ชันย่อยจัดการ State ต่างๆ (Refactored)
    // =========================================================
    void UpdateAudio(); // ระบบจัดการเสียงเพลง
    
    // โซน Update ลอจิก
    void UpdateSplash();
    void UpdateStory();
    void UpdateMenu();
    void UpdateCredits();
    void UpdatePlaying();
    void UpdateSurvival();
    void UpdateVictory();
    void UpdateLobby();

    // โซน Draw วาดภาพ
    void DrawSplash();
    void DrawStory();
    void DrawMenu();
    void DrawCredits();
    void DrawPlaying();
    void DrawSurvival();
    void DrawVictory();
    void DrawLobby();

    // --- โซน Update สำหรับคำนวณ Logic เกม ---
    void UpdateTimers();           // ลดเวลาคูลดาวน์/อมตะ/ตัวหนังสือสั่น ทั้งหมด
    void UpdateAirplaneIntro();   // โค้ดจัดการคัดซีนเครื่องบิน
    void UpdateBullets();           // จัดการพิกัดกระสุนวิ่งและการลบกระสุนเมื่อวิ่งไกลเกิน
    void UpdateEnemies();           // จัดการ AI ซอมบี้ตามสถานะ (เดิน/กัด/ชะงัก/ตาย) และการชน
    void UpdateItems();             // จัดการลอจิกการเดินชนเก็บของดรอปบนพื้น
    void UpdateCrates();            // จัดการลอจิกถังไม้ เช็คการโดนยิง และสุ่มดรอปไอเทม
    void UpdateCamera();            // จัดการกล้องแบบขอบสนาม (Camera Dead Zone) เลื่อนเมื่อชิดขอบจอ
    void UpdateBoss();            // จัดการลอจิกบอส (เดิน/โจมตี/ชะงัก/ตาย) และการชน
    void TriggerExplosion(float x, float y);       

    // --- โซน Draw สำหรับการวาดภาพแสดงผล ---
    void DrawWorld();           // วาดพื้นหลัง, แพลตฟอร์ม, และเป้าหมาย
};