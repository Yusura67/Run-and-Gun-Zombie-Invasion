// SplashState.cpp
#include "core/Game.h"

void Game::UpdateSplash() {
    splashTimer++;
    if (splashTimer > 420) { 
        currentState = GameState::MENU; 
        splashTimer = 0;
    }
}


void Game::DrawSplash() {
    uiManager.DrawSplash(splashTimer, assets.splashLogoTex, assets.logoTex);
}


