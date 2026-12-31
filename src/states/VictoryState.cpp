// VictoryState.cpp
#include "core/Game.h"

void Game::UpdateVictory() {
    Vector2 mousePos = GetMousePosition();
    Rectangle returnBtn = { GetScreenWidth()/2.0f - 125, GetScreenHeight() - 120.0f, 250, 60 };
    
    if ((CheckCollisionPointRec(mousePos, returnBtn) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_P)) {
        currentState = GameState::MENU;
    }
}

// =================================================================
// หมวด DRAW: การวาดภาพแต่ละหน้าจอ
// =================================================================


void Game::DrawVictory() {
    ClearBackground(RAYWHITE);
    uiManager.DrawVictory(player);
}


