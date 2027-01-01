// LobbyState.cpp
#include "core/Game.h"

void Game::UpdateLobby() {
    Vector2 mousePos = GetMousePosition();
    // Hitboxes match UIManager::DrawLobby
    Rectangle hostBtn = { GetScreenWidth()/2.0f - 180, GetScreenHeight()/2.0f - 70, 360, 50 };
    Rectangle joinBtn = { GetScreenWidth()/2.0f - 180, GetScreenHeight()/2.0f, 360, 50 };
    Rectangle ipBox   = { GetScreenWidth()/2.0f - 40, GetScreenHeight()/2.0f + 75, 200, 40 };
    Rectangle backBtn = { GetScreenWidth()/2.0f - 100, GetScreenHeight()/2.0f + 160, 200, 50 };

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        if (CheckCollisionPointRec(mousePos, ipBox)) typingIp = true;
        else typingIp = false;

        if (CheckCollisionPointRec(mousePos, hostBtn)) {
            requestHost = true;
            Reset();
            currentState = GameState::PLAYING;
            PlaySound(assets.airplaneArriveSound);
        }
        if (CheckCollisionPointRec(mousePos, joinBtn)) {
            requestJoin = true;
            Reset();
            currentState = GameState::PLAYING;
            PlaySound(assets.airplaneArriveSound);
        }
        if (CheckCollisionPointRec(mousePos, backBtn)) {
            currentState = GameState::MENU;
        }
    }

    if (typingIp) {
        int key = GetCharPressed();
        while (key > 0) {
            if (((key >= 48 && key <= 57) || key == 46) && joinIp.length() < 15) {
                joinIp += (char)key;
            }
            key = GetCharPressed();
        }
        if (IsKeyPressed(KEY_BACKSPACE) && joinIp.length() > 0) joinIp.pop_back();
    }
}

void Game::DrawLobby() {
    ClearBackground(RAYWHITE);
    Rectangle bgSrc = { 0, 0, (float)assets.bgTex.width, (float)assets.bgTex.height };
    Rectangle bgDest = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
    DrawTexturePro(assets.bgTex, bgSrc, bgDest, {0, 0}, 0.0f, Fade(WHITE, 0.5f));

    uiManager.DrawLobby(joinIp, typingIp);
}
