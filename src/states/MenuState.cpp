// MenuState.cpp
#include "core/Game.h"
#include <cmath>

void Game::UpdateMenu() {
    if (IsKeyPressed(KEY_ENTER)) {
        Reset(); 
        currentState = GameState::PLAYING;
        PlaySound(assets.airplaneArriveSound);
    }
    
    Vector2 mousePos = GetMousePosition();
    
    // ขยับพิกัด Y ของทุกปุ่มให้ห่างกันช่องละ 60 พิกเซล
    Rectangle creditBtn = { GetScreenWidth()/2.0f - 100, GetScreenHeight()/2.0f + 20.0f, 200, 50 };
    if (CheckCollisionPointRec(mousePos, creditBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        currentState = GameState::CREDITS;
    }

    Rectangle storyBtn = { GetScreenWidth()/2.0f - 100, GetScreenHeight()/2.0f + 80.0f, 200, 50 };
    if (CheckCollisionPointRec(mousePos, storyBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        currentState = GameState::STORY; 
    }

    Rectangle survivalBtn = { GetScreenWidth()/2.0f - 100, GetScreenHeight()/2.0f + 140.0f, 200, 50 };
    if (CheckCollisionPointRec(mousePos, survivalBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Reset(); 
        currentState = GameState::SURVIVAL; 
        currentCutscene = CutsceneType::SURVIVAL_INTRO;
        cutsceneTimer = 360; 
        currentWave = 1;
        
        platforms.clear(); enemies.clear(); crates.clear(); items.clear();

        platforms.push_back({ -400, 600, 2080, 200 }); 
        platforms.push_back({ -400, -500, 100, 1500 }); 
        platforms.push_back({ 1680, -500, 100, 1500 }); 

        player.x = GetScreenWidth() / 2.0f - 300.0f;
        player.y = 500.0f;

        isPhase3Escape = true; 
        friendRedEye = false;
        friendX = GetScreenWidth() / 2.0f; 
        friendY = -300.0f; 
        friendScale = 2.0f; 

        currentWave = 0; 
        waveAnnounceTimer = 0; 
    }

    Rectangle lobbyBtn = { GetScreenWidth()/2.0f - 100, GetScreenHeight()/2.0f + 200.0f, 200, 50 };
    if (CheckCollisionPointRec(mousePos, lobbyBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        currentState = GameState::LOBBY; 
    }
}


void Game::DrawMenu() {
    ClearBackground(RAYWHITE);
    
    Rectangle bgSrc = { 0, 0, (float)assets.bgTex.width, (float)assets.bgTex.height };
    Rectangle bgDest = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
    DrawTexturePro(assets.bgTex, bgSrc, bgDest, {0, 0}, 0.0f, WHITE);

    uiManager.DrawMenu();

    Vector2 mousePos = GetMousePosition();

    // วาดปุ่ม
    Rectangle storyBtn = { GetScreenWidth()/2.0f - 100, GetScreenHeight()/2.0f + 80.0f, 200, 50 };
    bool isHovering = CheckCollisionPointRec(mousePos, storyBtn);
    DrawRectangleRec(storyBtn, isHovering ? LIGHTGRAY : DARKGRAY);
    DrawRectangleLinesEx(storyBtn, 2, isHovering ? WHITE : GRAY);
    int textWidth = MeasureText("STORY", 20);
    DrawText("STORY", storyBtn.x + (storyBtn.width / 2) - (textWidth / 2), storyBtn.y + 15, 20, isHovering ? BLACK : WHITE);

    Rectangle survivalBtn = { GetScreenWidth()/2.0f - 100, GetScreenHeight()/2.0f + 140.0f, 200, 50 };
    bool isHoveringSurv = CheckCollisionPointRec(mousePos, survivalBtn);
    DrawRectangleRec(survivalBtn, isHoveringSurv ? MAROON : DARKGRAY);
    DrawRectangleLinesEx(survivalBtn, 2, isHoveringSurv ? RED : GRAY);
    int survTextWidth = MeasureText("SURVIVAL MODE", 20);
    DrawText("SURVIVAL MODE", survivalBtn.x + (survivalBtn.width / 2) - (survTextWidth / 2), survivalBtn.y + 15, 20, isHoveringSurv ? WHITE : LIGHTGRAY);

    Rectangle lobbyBtn = { GetScreenWidth()/2.0f - 100, GetScreenHeight()/2.0f + 200.0f, 200, 50 };
    bool isHoveringLobby = CheckCollisionPointRec(mousePos, lobbyBtn);
    DrawRectangleRec(lobbyBtn, isHoveringLobby ? DARKBLUE : DARKGRAY);
    DrawRectangleLinesEx(lobbyBtn, 2, isHoveringLobby ? BLUE : GRAY);
    int lobbyTextWidth = MeasureText("MULTIPLAYER", 20);
    DrawText("MULTIPLAYER", lobbyBtn.x + (lobbyBtn.width / 2) - (lobbyTextWidth / 2), lobbyBtn.y + 15, 20, isHoveringLobby ? WHITE : LIGHTGRAY);

    // =======================================================
    // 1. ป้าย BETA สติกเกอร์
    // =======================================================
    float time = GetTime();
    
    // สร้างจังหวะขยายขนาด (Breathing Effect) ด้วย Sine wave
    float betaScale = 1.0f + (sinf(time * 8.0f) * 0.15f); 
    
    const char* betaText = " BETA ";
    int betaFontSize = 18;
    float scaledFontSize = betaFontSize * betaScale;
    int betaTextWidth = MeasureText(betaText, betaFontSize); 
    
    // พิกัดมุมขวาบนของปุ่ม และองศาการเอียง
    Vector2 betaPos = { lobbyBtn.x + lobbyBtn.width - 5.0f, lobbyBtn.y + 5.0f };
    float rotation = -20.0f;
    
    // 1.1 วาดพื้นหลังป้ายสติกเกอร์สีแดง
    Rectangle stampRec = { betaPos.x, betaPos.y, (betaTextWidth + 12) * betaScale, (betaFontSize + 6) * betaScale };
    Vector2 stampOrigin = { stampRec.width / 2.0f, stampRec.height / 2.0f };
    DrawRectanglePro(stampRec, stampOrigin, rotation, RED);
    
    // 1.2 วาดเงาตัวหนังสือสีดำ
    Vector2 shadowPos = { betaPos.x + 2.0f, betaPos.y + 2.0f };
    Vector2 textOrigin = { (betaTextWidth * betaScale) / 2.0f, scaledFontSize / 2.0f };
    DrawTextPro(GetFontDefault(), betaText, shadowPos, textOrigin, rotation, scaledFontSize, 2, Fade(BLACK, 0.6f));
    
    // 1.3 วาดตัวหนังสือสีเหลือง
    DrawTextPro(GetFontDefault(), betaText, betaPos, textOrigin, rotation, scaledFontSize, 2, YELLOW);

    // =======================================================
    // 2. ข้อความเตือนใต้ปุ่ม
    // =======================================================
    const char* warningText = "[!] Work in Progress: Expect Bugs [!]";
    int warnWidth = MeasureText(warningText, 16);
    
    // สลับสีทุกๆ เสี้ยววินาที
    Color warnColor = ((int)(time * 6.0f) % 2 == 0) ? RED : ORANGE;
    
    // วาดข้อความเตือน
    DrawText(warningText, GetScreenWidth() / 2.0f - warnWidth / 2, lobbyBtn.y + 58, 16, warnColor);
}


