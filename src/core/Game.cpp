// Game.cpp
#include "core/Game.h"
#include <cmath>
#include <rlgl.h>


Game::Game() {
    Init();
}

void Game::Init() {
    InitWindow(screenWidth, screenHeight, "IT Year 3: Run & Gun Zombie Invasion!");
    SetTargetFPS(60);
    InitAudioDevice(); 
    HideCursor(); 

    currentState = GameState::SPLASH;;

    // โหลด Resources ทั้งหมดผ่าน AssetManager
    assets.LoadAll();

    // --- ตั้งค่าหน้าเนื้อเรื่อง ---
    storyTex = LoadTexture("assets/story.png"); 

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

    // ---------------------------------------------------------
    // Level Design: Platform Generation
    // ---------------------------------------------------------
    
    // Zone 1: ทางเข้าเมืองร้าง
    platforms.push_back({ 0, 500, 500, 200 }); 
    platforms.push_back({ 600, 440, 200, 50 });  
    platforms.push_back({ 900, 380, 200, 50 });  

    // Zone 2: หลุมมรณะ
    platforms.push_back({ 1200, 560, 500, 200 });
    platforms.push_back({ 1810, 560, 500, 200 });

    // Zone 3: หน้าผาสามเหลี่ยม
    platforms.push_back({ 2420, 500, 120, 50 });  
    platforms.push_back({ 2650, 420, 120, 50 });  
    platforms.push_back({ 2880, 480, 120, 50 });  
    platforms.push_back({ 3110, 380, 100, 50 });  
    platforms.push_back({ 3330, 500, 300, 50 });  

    // Zone 4: The Horde Gauntlet
    platforms.push_back({ 3730, 500, 2200, 200 }); 
    platforms.push_back({ 4060, 370, 200, 50 });  // จุดซุ่มยิง 1
    platforms.push_back({ 4800, 370, 200, 50 });  // จุดซุ่มยิง 2

    // Zone 5: ลานประลองซากวิหาร (Boss Arena)
    platforms.push_back({ 6100, 500, 3500, 200 });
    
    // เสาหินสำหรับหลบหลีกการโจมตี Boss Phase 2
    platforms.push_back({ 6700, 350, 250, 50 }); 
    platforms.push_back({ 7400, 350, 250, 50 }); 
    platforms.push_back({ 8100, 350, 250, 50 }); 

    // บัลลังก์บอส (โครงสร้างบันได 3 ขั้น)
    platforms.push_back({ 8800, 450, 800, 200 }); // ขั้นที่ 1
    platforms.push_back({ 8950, 400, 650, 200 }); // ขั้นที่ 2
    platforms.push_back({ 9100, 350, 500, 200 }); // ขั้นที่ 3 (ยอดบัลลังก์)
    
    // กำแพงล่องหนป้องกันผู้เล่นตกฉากด้านขวาสุด
    platforms.push_back({ 9600, -500, 100, 1200 }); 
    
    // ---------------------------------------------------------
    // Boss Status Reset
    // ---------------------------------------------------------
    boss.hp = boss.maxHp;           
    boss.active = false;            
    boss.state = BossState::IDLE;   
    boss.currentFrame = 0;          
    boss.frameCounter = 0;
    boss.attackCooldownTimer = 0;   
    boss.stateTimer = 0;            
    boss.isEnraged = false;         
    
    supplyDropTimer = 0;

    // รีเซ็ตตัวแปรสภาพแวดล้อมและสถานะ Phase 3
    isPhase3Escape = false;   
    friendRedEye = false;     
    friendScale = 1.0f;       
    cameraShakeTimer = 0;     
    screenFlashTimer = 0;

    // ตัวแปรรีเซ็ตเครื่องบินกู้ภัย
    escapePlaneState = 0;
    escapePilotFrame = 0;
    escapePilotTimer = 0;
    
    // ตั้งพิกัดบอส
    boss.x = 9150; 
    boss.y = 100; 
    
    goal = { -1000, -1000, 0, 0 };
    enemies.clear();
    crates.clear();

    // ---------------------------------------------------------
    // Entity Spawning: Crates & Enemies
    // ---------------------------------------------------------
    
    // กล่องเสบียง
    crates.push_back(Crate(200, 450));   
    crates.push_back(Crate(1450, 510));  
    crates.push_back(Crate(2050, 510));  
    crates.push_back(Crate(3500, 450));  
    crates.push_back(Crate(4100, 320));  
    crates.push_back(Crate(6200, 450));

    // ศัตรูทั่วไป
    enemies.push_back(Enemy(700, 390, 1.5f));  
    enemies.push_back(Enemy(1350, 510, 2.0f)); 
    enemies.push_back(Enemy(1550, 510, 1.5f)); 
    enemies.push_back(Enemy(1950, 510, 2.3f)); 
    enemies.push_back(Enemy(2430, 450, 0.8f)); 
    enemies.push_back(Enemy(2890, 430, 1.0f)); 

    // ศัตรูโซน Horde Gauntlet
    enemies.push_back(Enemy(3900, 450, 1.5f)); 
    enemies.push_back(Enemy(4100, 450, 2.5f)); 
    enemies.push_back(Enemy(4250, 450, 1.2f)); 
    enemies.push_back(Enemy(4450, 450, 2.8f)); 
    enemies.push_back(Enemy(4600, 450, 1.7f)); 
    enemies.push_back(Enemy(4800, 450, 2.2f)); 
    enemies.push_back(Enemy(5000, 450, 1.4f)); 
    enemies.push_back(Enemy(5200, 450, 3.0f)); 
    enemies.push_back(Enemy(5500, 450, 1.6f)); 

    // ---------------------------------------------------------
    // Camera Reset
    // ---------------------------------------------------------
    camera = { 0 };
    camera.target = { player.x, player.y };
    camera.offset = { (float)GetScreenWidth() / 2.0f, (float)GetScreenHeight() / 2.0f };
    camera.rotation = 0.0f;
    camera.zoom = 1.5f;

    currentCutscene = CutsceneType::NONE; 
    cutsceneTimer = 0; 
    phase2Triggered = false;
    gameOverSoundPlayed = false;

    currentCutscene = CutsceneType::AIRPLANE_DROP;

    // ตั้งค่าจุดเริ่มเครื่องบิน
    airplaneX = player.x - 50.0f; // อยู่ใกล้ๆ ตัวผู้เล่น
    airplaneY = -300.0f; // เริ่มจากนอกจอด้านบน
    airplanePhase = 0;

    pilotFrame = 0;
    pilotTimer = 0;
    planeFireFrame = 0;
    planeFireTimer = 0;

    // จับผู้เล่นไปยัดไว้ในเครื่องบินก่อน
    player.y = airplaneY;
    player.velocityY = 0;
}

void Game::Update() {
    // 1. ระบบพื้นฐาน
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

    // จัดการเสียงเพลงแยกไว้ต่างหาก
    UpdateAudio(); 

    // สับสวิตช์เลือกรันลอจิกตามหน้าจอ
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
    
    // สับสวิตช์เลือกวาดภาพตามหน้าจอ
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

    // =================================================================
    // ระบบฟื้นฟูเลือดและแอนิเมชันหลอดเลือด
    // =================================================================
    static int healFrameCounter = 0; // ตัวนับเวลาสไตล์เฟรมเรต

    // ลอจิกการฮีลเลือดจริง HP ให้ค่อยๆ เพิ่มขึ้นไปหาเป้าหมาย targetHp
    if (player.hp < player.targetHp) {
        healFrameCounter++;
        if (healFrameCounter >= 100) {
            healFrameCounter = 0;
            player.hp++;
        }
    } else {
        healFrameCounter = 0; // ถ้าเลือดเต็มเป้าหมายแล้ว ให้รีเซ็ตตัวนับเวลา
    }

    // ลอจิกควบคุมหลอดเลือดสีเขียว displayHp ให้วิ่งไล่ตามเลือดจริง
    if (player.displayHp < (float)player.hp) {
        player.displayHp += 0.03f; // ความเร็วในการวิ่งขึ้นของหลอดเขียว
        if (player.displayHp > (float)player.hp) player.displayHp = (float)player.hp;
    } 
    else if (player.displayHp > (float)player.hp) {
        player.displayHp = (float)player.hp;
    }

    // =================================================================
    // อัปเดตและลบขยะ Floating Text
    // =================================================================
    for (auto it = floatingTexts.begin(); it != floatingTexts.end(); ) {
        it->Update();
        if (it->lifeTimer <= 0) {
            it = floatingTexts.erase(it); // ลบออกจาก RAM เมื่อหมดเวลา
        } else {
            ++it;
        }
    }
}


void Game::UpdateAudio() {
    // Main Menu / Credits BGM
    if (currentState == GameState::MENU || currentState == GameState::CREDITS) {
        if (!IsMusicStreamPlaying(assets.menuMusic)) PlayMusicStream(assets.menuMusic);
        UpdateMusicStream(assets.menuMusic);
    } else {
        if (IsMusicStreamPlaying(assets.menuMusic)) StopMusicStream(assets.menuMusic); 
    }

    // Victory Screen BGM
    if (currentState == GameState::VICTORY) {
        if (!IsMusicStreamPlaying(assets.victoryMusic)) PlayMusicStream(assets.victoryMusic);
        UpdateMusicStream(assets.victoryMusic);
    } else {
        if (IsMusicStreamPlaying(assets.victoryMusic)) StopMusicStream(assets.victoryMusic);
    }

    // Story Screen BGM
    if (currentState == GameState::STORY) {
        if (!IsMusicStreamPlaying(assets.storyMusic)) PlayMusicStream(assets.storyMusic);
        UpdateMusicStream(assets.storyMusic);
    } else {
        if (IsMusicStreamPlaying(assets.storyMusic)) StopMusicStream(assets.storyMusic);
    }

    // Gameplay BGM Logic (รวมโหมด Playing และ Survival)
    if (currentState == GameState::PLAYING || currentState == GameState::SURVIVAL) {
        if (!player.isAlive) {
            if (IsMusicStreamPlaying(assets.gameplayMusic)) StopMusicStream(assets.gameplayMusic);
            if (IsMusicStreamPlaying(assets.bossMusic))     StopMusicStream(assets.bossMusic);
            if (IsMusicStreamPlaying(assets.finalBossMusic)) StopMusicStream(assets.finalBossMusic);
        }
        else if (isPhase3Escape || currentCutscene == CutsceneType::PHASE3_INTRO || currentCutscene == CutsceneType::SURVIVAL_INTRO) {
            if (IsMusicStreamPlaying(assets.gameplayMusic)) StopMusicStream(assets.gameplayMusic);
            if (IsMusicStreamPlaying(assets.bossMusic)) StopMusicStream(assets.bossMusic);
            
            if (!IsMusicStreamPlaying(assets.finalBossMusic)) PlayMusicStream(assets.finalBossMusic);
            UpdateMusicStream(assets.finalBossMusic);
        }
        else if (boss.active || currentCutscene == CutsceneType::INTRO || currentCutscene == CutsceneType::PHASE2 || boss.state == BossState::DEAD) {
            if (IsMusicStreamPlaying(assets.gameplayMusic)) StopMusicStream(assets.gameplayMusic);
            if (IsMusicStreamPlaying(assets.finalBossMusic)) StopMusicStream(assets.finalBossMusic);
            
            if (!IsMusicStreamPlaying(assets.bossMusic)) PlayMusicStream(assets.bossMusic);
            UpdateMusicStream(assets.bossMusic);
        }
        else {
            if (IsMusicStreamPlaying(assets.bossMusic)) StopMusicStream(assets.bossMusic);
            if (IsMusicStreamPlaying(assets.finalBossMusic)) StopMusicStream(assets.finalBossMusic);
            
            if (!IsMusicStreamPlaying(assets.gameplayMusic)) PlayMusicStream(assets.gameplayMusic);
            UpdateMusicStream(assets.gameplayMusic);
        }
    } else {
        if (IsMusicStreamPlaying(assets.gameplayMusic)) StopMusicStream(assets.gameplayMusic);
        if (IsMusicStreamPlaying(assets.bossMusic)) StopMusicStream(assets.bossMusic);
        if (IsMusicStreamPlaying(assets.finalBossMusic)) StopMusicStream(assets.finalBossMusic);
    }
}


void Game::UpdateCamera() {
    camera.offset = { GetScreenWidth() / 2.0f, GetScreenHeight() / 2.0f };
    
    // Cutscene Camera Modes
    if (currentCutscene == CutsceneType::INTRO || currentCutscene == CutsceneType::PHASE2) {
        
        float targetZoom = (boss.hp <= boss.maxHp / 2) ? 2.0f : 2.6f; 
        camera.zoom += (targetZoom - camera.zoom) * 0.05f; 
        
        float targetX = boss.x + boss.width / 2.0f;
        float feetY = boss.y + boss.height; 
        float targetY = feetY - 120.0f; 

        if (boss.hp <= boss.maxHp / 2) {
            targetY = feetY - 220.0f; 
        }
        
        camera.target.x += (targetX - camera.target.x) * 0.08f;
        camera.target.y += (targetY - camera.target.y) * 0.08f;
    } 
    // Normal Gameplay Camera Mode
    else {
        camera.zoom += (1.5f - camera.zoom) * 0.05f; 
        
        if (currentCutscene == CutsceneType::AIRPLANE_DROP) {
            // ล็อคแกน Y ไว้ที่พื้น (สมมติว่าพื้นคือประมาณ 400-500) 
            camera.target.y += (400.0f - camera.target.y) * 0.1f; 
        } else {
            // โค้ดเดิม: กล้องวิ่งตามแกน Y ของผู้เล่น
            camera.target.y += (player.y - camera.target.y) * 0.1f;
        }

        float visibleWidth = GetScreenWidth() / camera.zoom;
        float edgeMargin = visibleWidth * 0.35f; 
        float leftThreshold = camera.target.x - (visibleWidth / 2.0f) + edgeMargin;
        float rightThreshold = camera.target.x + (visibleWidth / 2.0f) - edgeMargin;

        if (player.x > rightThreshold) camera.target.x = player.x - (visibleWidth / 2.0f) + edgeMargin;
        else if (player.x < leftThreshold) camera.target.x = player.x + (visibleWidth / 2.0f) - edgeMargin;

        if (camera.target.x < visibleWidth / 2.0f) camera.target.x = visibleWidth / 2.0f;
    }
}

// -----------------------------------------------------------------
// Render Game World
// -----------------------------------------------------------------

bool Game::ShouldClose() const {
    return WindowShouldClose();
}

void Game::Close() {
    if (storyTex.id > 0) UnloadTexture(storyTex);

    assets.UnloadAll(); 
    CloseAudioDevice();
    CloseWindow();
}


