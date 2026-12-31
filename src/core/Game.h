// Game.h
#pragma once
#include <raylib.h>
#include <string>
#include <vector>

#include "core/AssetManager.h"
#include "effects/Effects.h"
#include "entities/Boss.h"
#include "entities/Enemy.h"
#include "entities/FlyingDemon.h"
#include "entities/Player.h"
#include "entities/Props.h"
#include "ui/UIManager.h"

class Game {
public:
    Game();
    void Init();
    void Reset();
    void Update();
    void Draw();
    bool ShouldClose() const;
    void Close();

    // Shared entities & world state
    Player player;
    Player player2;
    Boss boss;
    std::vector<Bullet> bullets;
    std::vector<Item> items;
    std::vector<Enemy> enemies;
    std::vector<Crate> crates;
    std::vector<FlyingDemon> flyingDemons;
    std::vector<Rectangle> platforms;
    std::vector<FloatingText> floatingTexts;
    std::vector<int> recentlyCollectedItems;
    Rectangle goal{};
    Camera2D camera{};

    AssetManager assets;
    UIManager uiManager;

    // Multiplayer / lobby state
    bool isHost = true;
    bool requestHost = false;
    bool requestJoin = false;
    std::string joinIp = "127.0.0.1";
    bool typingIp = false;

private:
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

    enum class CutsceneType {
        NONE,
        WARNING,
        INTRO,
        PHASE2,
        PHASE3_INTRO,
        SURVIVAL_INTRO,
        AIRPLANE_DROP
    };

    // Display & physics constants
    static constexpr int screenWidth = 1600;
    static constexpr int screenHeight = 900;
    static constexpr float gravity = 0.5f;
    static constexpr float jumpForce = -10.0f;

    GameState currentState = GameState::SPLASH;
    CutsceneType currentCutscene = CutsceneType::NONE;

    // Timers & flags
    int cameraShakeTimer = 0;
    int screenFlashTimer = 0;
    int supplyDropTimer = 0;
    int phase3Delay = 0;
    int splashTimer = 0;
    int healFrameCounter = 0;
    int cutsceneTimer = 0;
    bool isPaused = false;
    bool gameOverSoundPlayed = false;
    bool phase2Triggered = false;
    bool isPhase3Escape = false;

    // VFX queues
    std::vector<ExplosionEffect> explosions;
    std::vector<BloodEffect> bloodEffects;

    // Intro airplane cutscene state (airplanePhase: 0=descend, 1=drop, 2=thumbs-up, 3=depart)
    float airplaneX = 0.0f;
    float airplaneY = 0.0f;
    int airplanePhase = 0;
    int pilotFrame = 0;
    int pilotTimer = 0;
    int planeFireFrame = 0;
    int planeFireTimer = 0;

    // Final boss (Phase 3) state
    float friendX = 0.0f;
    float friendY = 0.0f;
    float friendScale = 1.0f;
    bool friendRedEye = false;

    // Rescue airplane state (0=idle, 1=approaching, 2=waiting at goal, 3=animating escape)
    float escapePlaneX = 0.0f;
    float escapePlaneY = 0.0f;
    float escapePlaneBaseY = 0.0f;
    int escapePlaneState = 0;
    int escapePilotFrame = 0;
    int escapePilotTimer = 0;

    // UI button bounds
    Rectangle btnReplayVideo{};
    Rectangle btnStartGame{};
    Rectangle btnGoToStory{};

    // Survival wave state
    int currentWave = 0;
    int enemiesRemaining = 0;
    int enemiesToSpawn = 0;
    int waveSpawnTimer = 0;
    int waveAnnounceTimer = 0;

    // Core systems
    void UpdateAudio();
    void UpdateTimers();
    void UpdateCamera();

    // State update handlers
    void UpdateSplash();
    void UpdateStory();
    void UpdateMenu();
    void UpdateCredits();
    void UpdatePlaying();
    void UpdateSurvival();
    void UpdateVictory();
    void UpdateLobby();

    // State draw handlers
    void DrawSplash();
    void DrawStory();
    void DrawMenu();
    void DrawCredits();
    void DrawPlaying();
    void DrawSurvival();
    void DrawVictory();
    void DrawLobby();

    // Gameplay & rendering systems
    void UpdateAirplaneIntro();
    void UpdateBullets();
    void UpdateEnemies();
    void UpdateBoss();
    void UpdateItems();
    void UpdateCrates();
    void TriggerExplosion(float x, float y);
    void DrawWorld();
};
