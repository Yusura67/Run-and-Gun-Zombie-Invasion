// Game.cpp
#include "core/Game.h"

namespace {
    void SyncMusicStream(Music& music, bool shouldPlay) {
        if (shouldPlay) {
            if (!IsMusicStreamPlaying(music)) PlayMusicStream(music);
            UpdateMusicStream(music);
        } else if (IsMusicStreamPlaying(music)) {
            StopMusicStream(music);
        }
    }
}

Game::Game() {
    Init();
}

void Game::Init() {
    InitWindow(screenWidth, screenHeight, "IT Year 3: Run & Gun Zombie Invasion!");
    SetTargetFPS(60);
    InitAudioDevice();
    HideCursor();

    currentState = GameState::SPLASH;
    assets.LoadAll();
    Reset();
}

void Game::Reset() {
    player.Reset();
    player2.Reset();
    bullets.clear();
    items.clear();
    platforms.clear();
    flyingDemons.clear();
    floatingTexts.clear();
    explosions.clear();
    bloodEffects.clear();
    enemies.clear();
    crates.clear();

    // Zone 1: Abandoned city entrance
    platforms.push_back({ 0, 500, 500, 200 });
    platforms.push_back({ 600, 440, 200, 50 });
    platforms.push_back({ 900, 380, 200, 50 });

    // Zone 2: Gap pits
    platforms.push_back({ 1200, 560, 500, 200 });
    platforms.push_back({ 1810, 560, 500, 200 });

    // Zone 3: Cliffside jumps
    platforms.push_back({ 2420, 500, 120, 50 });
    platforms.push_back({ 2650, 420, 120, 50 });
    platforms.push_back({ 2880, 480, 120, 50 });
    platforms.push_back({ 3110, 380, 100, 50 });
    platforms.push_back({ 3330, 500, 300, 50 });

    // Zone 4: Horde gauntlet
    platforms.push_back({ 3730, 500, 2200, 200 });
    platforms.push_back({ 4060, 370, 200, 50 });
    platforms.push_back({ 4800, 370, 200, 50 });

    // Zone 5: Boss arena & elevated pillars for Phase 2
    platforms.push_back({ 6100, 500, 3500, 200 });
    platforms.push_back({ 6700, 350, 250, 50 });
    platforms.push_back({ 7400, 350, 250, 50 });
    platforms.push_back({ 8100, 350, 250, 50 });

    // Boss throne (3-step staircase)
    platforms.push_back({ 8800, 450, 800, 200 });
    platforms.push_back({ 8950, 400, 650, 200 });
    platforms.push_back({ 9100, 350, 500, 200 });

    // Right-edge boundary wall
    platforms.push_back({ 9600, -500, 100, 1200 });

    // Reset boss state
    boss.hp = boss.maxHp;
    boss.active = false;
    boss.state = BossState::IDLE;
    boss.currentFrame = 0;
    boss.frameCounter = 0;
    boss.attackCooldownTimer = 0;
    boss.stateTimer = 0;
    boss.isEnraged = false;
    boss.x = 9150;
    boss.y = 100;

    // Reset timers, flags, and Phase 3 / escape plane state
    supplyDropTimer = 0;
    healFrameCounter = 0;
    cameraShakeTimer = 0;
    screenFlashTimer = 0;
    cutsceneTimer = 0;
    phase2Triggered = false;
    gameOverSoundPlayed = false;
    isPhase3Escape = false;
    friendRedEye = false;
    friendScale = 1.0f;
    escapePlaneState = 0;
    escapePilotFrame = 0;
    escapePilotTimer = 0;
    goal = { -1000, -1000, 0, 0 };

    // Supply crates
    crates.push_back(Crate(200, 450));
    crates.push_back(Crate(1450, 510));
    crates.push_back(Crate(2050, 510));
    crates.push_back(Crate(3500, 450));
    crates.push_back(Crate(4100, 320));
    crates.push_back(Crate(6200, 450));

    // Standard enemies
    enemies.push_back(Enemy(700, 390, 1.5f));
    enemies.push_back(Enemy(1350, 510, 2.0f));
    enemies.push_back(Enemy(1550, 510, 1.5f));
    enemies.push_back(Enemy(1950, 510, 2.3f));
    enemies.push_back(Enemy(2430, 450, 0.8f));
    enemies.push_back(Enemy(2890, 430, 1.0f));

    // Horde gauntlet enemies
    enemies.push_back(Enemy(3900, 450, 1.5f));
    enemies.push_back(Enemy(4100, 450, 2.5f));
    enemies.push_back(Enemy(4250, 450, 1.2f));
    enemies.push_back(Enemy(4450, 450, 2.8f));
    enemies.push_back(Enemy(4600, 450, 1.7f));
    enemies.push_back(Enemy(4800, 450, 2.2f));
    enemies.push_back(Enemy(5000, 450, 1.4f));
    enemies.push_back(Enemy(5200, 450, 3.0f));
    enemies.push_back(Enemy(5500, 450, 1.6f));

    // Reset camera
    camera = { 0 };
    camera.target = { player.x, player.y };
    camera.offset = { (float)GetScreenWidth() / 2.0f, (float)GetScreenHeight() / 2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.5f;

    // Initialize intro airplane drop cutscene
    currentCutscene = CutsceneType::AIRPLANE_DROP;
    airplaneX = player.x - 50.0f;
    airplaneY = -300.0f;
    airplanePhase = 0;
    pilotFrame = 0;
    pilotTimer = 0;
    planeFireFrame = 0;
    planeFireTimer = 0;

    player.y = airplaneY;
    player.velocityY = 0;
}

void Game::Update() {
    if (IsKeyPressed(KEY_F)) {
        if (!IsWindowFullscreen()) {
            int monitor = GetCurrentMonitor();
            SetWindowSize(GetMonitorWidth(monitor), GetMonitorHeight(monitor));
            ToggleFullscreen();
        } else {
            ToggleFullscreen();
            SetWindowSize(screenWidth, screenHeight);
        }
    }

    if (currentState == GameState::PLAYING && player.isAlive && !player.isWinner && !isPaused) {
        HideCursor();
    } else {
        ShowCursor();
    }

    UpdateAudio();

    switch (currentState) {
        case GameState::SPLASH:   UpdateSplash(); break;
        case GameState::STORY:    UpdateStory(); break;
        case GameState::MENU:     UpdateMenu(); break;
        case GameState::CREDITS:  UpdateCredits(); break;
        case GameState::PLAYING:  UpdatePlaying(); break;
        case GameState::SURVIVAL: UpdateSurvival(); break;
        case GameState::VICTORY:  UpdateVictory(); break;
        case GameState::LOBBY:    UpdateLobby(); break;
    }
}

void Game::Draw() {
    BeginDrawing();

    switch (currentState) {
        case GameState::SPLASH:   DrawSplash(); break;
        case GameState::STORY:    DrawStory(); break;
        case GameState::MENU:     DrawMenu(); break;
        case GameState::CREDITS:  DrawCredits(); break;
        case GameState::PLAYING:  DrawPlaying(); break;
        case GameState::SURVIVAL: DrawSurvival(); break;
        case GameState::VICTORY:  DrawVictory(); break;
        case GameState::LOBBY:    DrawLobby(); break;
    }

    EndDrawing();
}

void Game::UpdateTimers() {
    if (player.iframeTimer > 0) player.iframeTimer--;
    if (cameraShakeTimer > 0) cameraShakeTimer--;
    if (screenFlashTimer > 0) screenFlashTimer--;
    if (player.shootCooldownTimer > 0) player.shootCooldownTimer--;
    if (player.outOfAmmoTimer > 0) player.outOfAmmoTimer--;

    // Gradual HP regeneration toward targetHp
    if (player.hp < player.targetHp) {
        healFrameCounter++;
        if (healFrameCounter >= 100) {
            healFrameCounter = 0;
            player.hp++;
        }
    } else {
        healFrameCounter = 0;
    }

    // Smoothly interpolate the green HP bar toward actual HP
    if (player.displayHp < (float)player.hp) {
        player.displayHp += 0.03f;
        if (player.displayHp > (float)player.hp) player.displayHp = (float)player.hp;
    } else if (player.displayHp > (float)player.hp) {
        player.displayHp = (float)player.hp;
    }

    // Update and prune expired floating combat text
    for (auto it = floatingTexts.begin(); it != floatingTexts.end(); ) {
        it->Update();
        if (it->lifeTimer <= 0) {
            it = floatingTexts.erase(it);
        } else {
            ++it;
        }
    }
}

void Game::UpdateAudio() {
    const bool inGameplay = (currentState == GameState::PLAYING || currentState == GameState::SURVIVAL);
    const bool playFinalBoss = inGameplay && player.isAlive &&
        (isPhase3Escape || currentCutscene == CutsceneType::PHASE3_INTRO || currentCutscene == CutsceneType::SURVIVAL_INTRO);
    const bool playBoss = inGameplay && player.isAlive && !playFinalBoss &&
        (boss.active || currentCutscene == CutsceneType::INTRO || currentCutscene == CutsceneType::PHASE2 || boss.state == BossState::DEAD);
    const bool playStandard = inGameplay && player.isAlive && !playFinalBoss && !playBoss;

    SyncMusicStream(assets.menuMusic, currentState == GameState::MENU || currentState == GameState::CREDITS);
    SyncMusicStream(assets.victoryMusic, currentState == GameState::VICTORY);
    SyncMusicStream(assets.storyMusic, currentState == GameState::STORY);
    SyncMusicStream(assets.finalBossMusic, playFinalBoss);
    SyncMusicStream(assets.bossMusic, playBoss);
    SyncMusicStream(assets.gameplayMusic, playStandard);
}

void Game::UpdateCamera() {
    camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };

    if (currentCutscene == CutsceneType::INTRO || currentCutscene == CutsceneType::PHASE2) {
        float targetZoom = (boss.hp <= boss.maxHp / 2) ? 2.0f : 2.6f;
        camera.zoom += (targetZoom - camera.zoom) * 0.05f;

        float targetX = boss.x + boss.width / 2.0f;
        float feetY = boss.y + boss.height;
        float targetY = (boss.hp <= boss.maxHp / 2) ? (feetY - 220.0f) : (feetY - 120.0f);

        camera.target.x += (targetX - camera.target.x) * 0.08f;
        camera.target.y += (targetY - camera.target.y) * 0.08f;
        return;
    }

    camera.zoom += (1.5f - camera.zoom) * 0.05f;

    // Keep camera vertically anchored near ground level during the airplane drop intro
    float desiredY = (currentCutscene == CutsceneType::AIRPLANE_DROP) ? 400.0f : player.y;
    camera.target.y += (desiredY - camera.target.y) * 0.1f;

    // Horizontal dead-zone follow clamped at the left world edge
    float visibleWidth = GetScreenWidth() / camera.zoom;
    float edgeMargin = visibleWidth * 0.35f;
    float leftThreshold = camera.target.x - (visibleWidth / 2.0f) + edgeMargin;
    float rightThreshold = camera.target.x + (visibleWidth / 2.0f) - edgeMargin;

    if (player.x > rightThreshold) camera.target.x = player.x - (visibleWidth / 2.0f) + edgeMargin;
    else if (player.x < leftThreshold) camera.target.x = player.x + (visibleWidth / 2.0f) - edgeMargin;

    if (camera.target.x < visibleWidth / 2.0f) camera.target.x = visibleWidth / 2.0f;
}

bool Game::ShouldClose() const {
    return WindowShouldClose();
}

void Game::Close() {
    assets.UnloadAll();
    CloseAudioDevice();
    CloseWindow();
}
