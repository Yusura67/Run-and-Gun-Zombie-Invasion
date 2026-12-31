// StoryState.cpp
#include "core/Game.h"
#include <cstdlib>

void Game::UpdateStory() {
    Vector2 mousePos = GetMousePosition();
    Rectangle btnVideoTopRight = { (float)GetScreenWidth() - 250.0f, 40.0f, 200.0f, 50.0f };

    if (CheckCollisionPointRec(mousePos, btnVideoTopRight) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        bool wasFullscreen = IsWindowFullscreen(); 
        if (wasFullscreen) ToggleFullscreen(); 

        PauseMusicStream(assets.storyMusic);
        system("start /wait wmplayer \"%CD%\\assets\\intro.mp4\" /fullscreen /close");
        ResumeMusicStream(assets.storyMusic);
        
        if (wasFullscreen) ToggleFullscreen(); 
    }

    if (IsKeyReleased(KEY_ENTER)) {
        currentState = GameState::MENU;
    }
}


void Game::DrawStory() {
    uiManager.DrawStory(assets.storyTex, assets.zombieIdleSheet);
}


