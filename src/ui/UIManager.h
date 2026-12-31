// UIManager.h
#pragma once
#include <raylib.h>
#include <string>
#include "entities/Player.h"

class UIManager {
public:
    void DrawMenu() const;
    void DrawHUD(const Player& player) const;
    void DrawCredits(Texture2D profileTex, Texture2D logoTex) const;
    void DrawVictory(const Player& player) const;
    void DrawLobby(const std::string& ipInput, bool typingIp) const;
    void DrawSplash(int splashTimer, Texture2D splashLogoTex, Texture2D deptLogoTex) const;
    void DrawStory(Texture2D storyTex, Texture2D zombieIdleSheet) const;
};
