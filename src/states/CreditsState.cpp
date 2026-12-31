// CreditsState.cpp
#include "core/Game.h"

void Game::UpdateCredits() {
    Vector2 mousePos = GetMousePosition();
    Rectangle backBtn = { GetScreenWidth()/2.0f - 100, GetScreenHeight() - 100.0f, 200, 50 };
    if ((CheckCollisionPointRec(mousePos, backBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ESCAPE)) {
        currentState = GameState::MENU;
    }
}


void Game::DrawCredits() {
    ClearBackground(RAYWHITE);
    Rectangle bgSrc = { 0, 0, (float)assets.bgTex.width, (float)assets.bgTex.height };
    Rectangle bgDest = { 0, 0, (float)GetScreenWidth(), (float)GetScreenHeight() };
    DrawTexturePro(assets.bgTex, bgSrc, bgDest, {0, 0}, 0.0f, WHITE);

    uiManager.DrawCredits(assets.profileTex, assets.logoTex);
}


