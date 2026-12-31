// UIManager.cpp
#include "ui/UIManager.h"
#include <cmath>

namespace {
    constexpr float kHudBaseWidth = 1280.0f;

    float CalcFadeAlpha(int timer) {
        if (timer < 60) return timer / 60.0f;
        if (timer < 150) return 1.0f;
        return 1.0f - ((timer - 150) / 60.0f);
    }

    void DrawCenteredText(const char* text, int y, int fontSize, Color color) {
        int width = MeasureText(text, fontSize);
        DrawText(text, GetScreenWidth() / 2 - width / 2, y, fontSize, color);
    }
}

void UIManager::DrawMenu() const {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawCenteredText("RUN & GUN: ZOMBIE INVASION", sh / 2 - 130, 60, MAROON);

    if (static_cast<int>(GetTime() * 2) % 2 == 0) {
        DrawCenteredText("Press [ENTER] to Start", sh / 2 - 40, 30, DARKGRAY);
    }

    DrawCenteredText("Developed by: U-Soup Jamjumrass IT 11", sh - 50, 20, BLACK);

    int btnWidth = 200;
    int btnHeight = 50;
    int btnX = sw / 2 - btnWidth / 2;
    int btnY = sh / 2 + 20;
    Rectangle btnRec = { static_cast<float>(btnX), static_cast<float>(btnY),
                         static_cast<float>(btnWidth), static_cast<float>(btnHeight) };

    if (CheckCollisionPointRec(GetMousePosition(), btnRec)) {
        DrawRectangleRec(btnRec, GRAY);
        DrawRectangleLinesEx(btnRec, 3, LIME);
    } else {
        DrawRectangleRec(btnRec, DARKGRAY);
    }
    DrawText("CREDITS", btnX + 50, btnY + 15, 20, WHITE);
}

void UIManager::DrawHUD(const Player& player) const {
    float scale = static_cast<float>(GetScreenWidth()) / kHudBaseWidth;

    float uiX = 20.0f * scale;
    float uiY = 40.0f * scale;
    float uiMaxWidth = 200.0f * scale;
    float uiHeight = 20.0f * scale;

    // HP bar (maroon shows pending regen targetHp, foreground tracks displayHp)
    float targetHpPercent = static_cast<float>(player.targetHp) / static_cast<float>(player.maxHp);
    float currentHpPercent = static_cast<float>(player.displayHp) / static_cast<float>(player.maxHp);
    if (currentHpPercent < 0.0f) currentHpPercent = 0.0f;

    Color playerHpColor = LIME;
    if (currentHpPercent <= 0.5f) playerHpColor = ORANGE;
    if (currentHpPercent <= 0.2f) playerHpColor = RED;

    DrawRectangle(uiX - (2.0f * scale), uiY - (2.0f * scale),
                  uiMaxWidth + (4.0f * scale), uiHeight + (4.0f * scale), DARKGRAY);
    DrawRectangle(uiX, uiY, uiMaxWidth, uiHeight, BLACK);
    DrawRectangle(uiX, uiY, uiMaxWidth * targetHpPercent, uiHeight, MAROON);
    DrawRectangle(uiX, uiY, uiMaxWidth * currentHpPercent, uiHeight, playerHpColor);

    int hpFontSize = static_cast<int>(16 * scale);
    if (hpFontSize < 10) hpFontSize = 10;
    DrawText(TextFormat("HP: %d / %d", player.hp, player.maxHp),
             uiX + (5.0f * scale), uiY + (2.0f * scale), hpFontSize, WHITE);

    // Low HP vignette pulse
    if (player.isAlive && currentHpPercent <= 0.3f) {
        float pulse = (sinf(GetTime() * 8.0f) + 1.0f) / 2.0f;
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(RED, 0.15f * pulse));
        DrawRectangleLinesEx({ 0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) },
                             20.0f * scale, Fade(RED, 0.4f * pulse));
    }

    // Score display
    int scoreFontSize = static_cast<int>(24 * scale);
    DrawText(TextFormat("SCORE: %d", player.score),
             uiX + uiMaxWidth + (20.0f * scale), uiY - (2.0f * scale), scoreFontSize, GOLD);

    // Ammo & reload status
    float ammoY = uiY + uiHeight + (15.0f * scale);
    int wt = player.weaponType;

    if (player.isReloading) {
        int reloadFontSize = static_cast<int>(22 * scale);
        if ((player.reloadTimer / 10) % 2 == 0) {
            DrawText("RELOADING...", uiX, ammoY, reloadFontSize, RED);
        }
    } else {
        int fontSize = static_cast<int>(22 * scale);
        float drawX = uiX;
        float drawY = ammoY;
        Color ammoColor = DARKGRAY;

        if (player.ammo[wt] == 0 && player.reserveAmmo[wt] == 0) ammoColor = RED;
        else if (player.ammo[wt] <= (wt == 1 ? 0 : 5)) ammoColor = ORANGE;

        if (player.outOfAmmoTimer > 0) {
            fontSize = static_cast<int>(28 * scale);
            ammoColor = RED;
            drawX += GetRandomValue(-3, 3) * scale;
            drawY += GetRandomValue(-3, 3) * scale;
        }

        const char* weaponName = (wt == 1) ? "RPG" : "PISTOL";
        DrawText(TextFormat("%s AMMO: %d / %d", weaponName, player.ammo[wt], player.reserveAmmo[wt]),
                 drawX, drawY, fontSize, ammoColor);
    }

    // Controls hint bar
    if (player.isAlive && !player.isWinner) {
        int tutorialFontSize = static_cast<int>(20 * scale);
        DrawText("A/D = Move | Space = Jump | Click = Shoot | R = Reload | O = Pause | F = Fullscreen",
                 10.0f * scale, 10.0f * scale, tutorialFontSize, DARKGRAY);
    }

    // Crosshair
    Vector2 mousePos = GetMousePosition();
    float chRadius = 8.0f * scale;
    float chLineStart = 6.0f * scale;
    float chLineEnd = 14.0f * scale;

    DrawCircleLines(mousePos.x, mousePos.y, chRadius, RED);
    DrawCircle(mousePos.x, mousePos.y, 2.0f * scale, RED);
    DrawLine(mousePos.x - chLineEnd, mousePos.y, mousePos.x - chLineStart, mousePos.y, RED);
    DrawLine(mousePos.x + chLineStart, mousePos.y, mousePos.x + chLineEnd, mousePos.y, RED);
    DrawLine(mousePos.x, mousePos.y - chLineEnd, mousePos.x, mousePos.y - chLineStart, RED);
    DrawLine(mousePos.x, mousePos.y + chLineStart, mousePos.x, mousePos.y + chLineEnd, RED);

    // Game Over overlay
    if (!player.isAlive) {
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.75f));
        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(MAROON, 0.15f));

        int goFontSize = static_cast<int>(55 * scale);
        const char* goText = "YOU WERE OVERRUN!";
        int goWidth = MeasureText(goText, goFontSize);
        float titleY = GetScreenHeight() / 2 - (140.0f * scale);

        DrawText(goText, GetScreenWidth() / 2 - goWidth / 2 + (3 * scale), titleY + (3 * scale), goFontSize, BLACK);
        DrawText(goText, GetScreenWidth() / 2 - goWidth / 2, titleY, goFontSize, RED);

        int statFontSize = static_cast<int>(26 * scale);
        float statY = GetScreenHeight() / 2 - (50.0f * scale);
        DrawCenteredText(TextFormat("FINAL SCORE: %d", player.score), static_cast<int>(statY), statFontSize, WHITE);

        const char* comment = "ZOMBIE FOOD";
        Color commentColor = GRAY;
        if (player.score >= 500) { comment = "LEGENDARY SURVIVOR"; commentColor = GOLD; }
        else if (player.score >= 300) { comment = "HARD TO KILL"; commentColor = ORANGE; }
        else if (player.score >= 150) { comment = "BRAVE SOLDIER"; commentColor = LIME; }

        float commentY = GetScreenHeight() / 2 - (10.0f * scale);
        DrawCenteredText(TextFormat("SURVIVAL STATUS: %s", comment), static_cast<int>(commentY), statFontSize, commentColor);

        float causeY = GetScreenHeight() / 2 + (30.0f * scale);
        DrawCenteredText(TextFormat("CAUSE OF DEATH: %s", player.deathCause.c_str()), static_cast<int>(causeY), statFontSize, RED);

        int btnWidth = static_cast<int>(260 * scale);
        int btnHeight = static_cast<int>(55 * scale);
        int btnX = GetScreenWidth() / 2 - btnWidth / 2;
        int btnY = GetScreenHeight() / 2 + (90.0f * scale);
        Rectangle btnRec = { static_cast<float>(btnX), static_cast<float>(btnY),
                             static_cast<float>(btnWidth), static_cast<float>(btnHeight) };

        bool isHovering = CheckCollisionPointRec(mousePos, btnRec);
        DrawRectangleRec(btnRec, isHovering ? MAROON : DARKGRAY);
        DrawRectangleLinesEx(btnRec, 2.0f * scale, isHovering ? RED : GRAY);

        int btnTextSize = static_cast<int>(20 * scale);
        const char* btnText = "REDEPLOY (Press P)";
        int btnTextWidth = MeasureText(btnText, btnTextSize);
        DrawText(btnText, btnX + btnWidth / 2 - btnTextWidth / 2,
                 btnY + (btnHeight / 2 - btnTextSize / 2), btnTextSize, isHovering ? WHITE : LIGHTGRAY);
    }

    // Inline victory prompt
    if (player.isWinner) {
        DrawCenteredText("YOU WIN!", GetScreenHeight() / 2 - static_cast<int>(30.0f * scale),
                         static_cast<int>(40 * scale), GREEN);
        DrawCenteredText("Press 'P' to Play Again", GetScreenHeight() / 2 + static_cast<int>(20.0f * scale),
                         static_cast<int>(20 * scale), DARKGRAY);
    }
}

void UIManager::DrawCredits(Texture2D profileTex, Texture2D logoTex) const {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawCenteredText("DEVELOPER CREDITS", 80, 50, MAROON);

    DrawTexture(profileTex, sw / 2 - profileTex.width - 20, 180, WHITE);
    DrawTexture(logoTex, sw / 2 + 20, 180, WHITE);

    DrawCenteredText("U-Soup Jamjumrass", 450, 40, DARKGRAY);
    DrawCenteredText("Student ID: 67219010011", 500, 20, GRAY);
    DrawCenteredText("Information Technology - Game Development", 530, 20, GRAY);

    int btnWidth = 200;
    int btnHeight = 50;
    int btnX = sw / 2 - btnWidth / 2;
    int btnY = sh - 100;
    Rectangle btnRec = { static_cast<float>(btnX), static_cast<float>(btnY),
                         static_cast<float>(btnWidth), static_cast<float>(btnHeight) };

    if (CheckCollisionPointRec(GetMousePosition(), btnRec)) {
        DrawRectangleRec(btnRec, GRAY);
        DrawRectangleLinesEx(btnRec, 3, RED);
    } else {
        DrawRectangleRec(btnRec, DARKGRAY);
    }
    DrawText("BACK", btnX + 70, btnY + 15, 20, WHITE);
}

void UIManager::DrawVictory(const Player& player) const {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    DrawRectangle(0, 0, sw, sh, Fade(GOLD, 0.2f));
    DrawCenteredText("MISSION ACCOMPLISHED", 100, 60, DARKGREEN);

    int panelY = 220;
    DrawText(TextFormat("FINAL SCORE: %d", player.score), sw / 2 - 150, panelY, 30, BLACK);
    DrawText(TextFormat("HEALTH REMAINING: %d", player.hp), sw / 2 - 150, panelY + 50, 30, BLACK);

    const char* rank = "C";
    Color rankColor = GRAY;
    if (player.score >= 500 && player.hp >= 8) { rank = "S"; rankColor = GOLD; }
    else if (player.score >= 300) { rank = "A"; rankColor = ORANGE; }
    else if (player.score >= 150) { rank = "B"; rankColor = LIME; }

    DrawText("RANK", sw / 2 - 20, panelY + 120, 20, DARKGRAY);
    DrawCenteredText(rank, panelY + 150, 120, rankColor);

    int btnWidth = 250;
    int btnHeight = 60;
    int btnX = sw / 2 - btnWidth / 2;
    int btnY = sh - 120;
    Rectangle btnRec = { static_cast<float>(btnX), static_cast<float>(btnY),
                         static_cast<float>(btnWidth), static_cast<float>(btnHeight) };

    if (CheckCollisionPointRec(GetMousePosition(), btnRec)) {
        DrawRectangleRec(btnRec, DARKGREEN);
        DrawRectangleLinesEx(btnRec, 3, GREEN);
    } else {
        DrawRectangleRec(btnRec, MAROON);
    }
    DrawText("RETURN TO HQ", btnX + 45, btnY + 20, 22, WHITE);
}

void UIManager::DrawSplash(int splashTimer, Texture2D splashLogoTex, Texture2D deptLogoTex) const {
    ClearBackground(BLACK);

    if (splashTimer <= 210) {
        float alpha = CalcFadeAlpha(splashTimer);
        if (splashLogoTex.id != 0) {
            float drawX = (GetScreenWidth() - splashLogoTex.width) / 2.0f;
            float drawY = (GetScreenHeight() - splashLogoTex.height) / 2.0f;
            DrawTexture(splashLogoTex, drawX, drawY, Fade(WHITE, alpha));
        }
        return;
    }

    float alpha = CalcFadeAlpha(splashTimer - 210);
    const char* text1 = "DEVELOPED BY Yusoup Jamjumrass";
    const char* text2 = "INFORMATION TECHNOLOGY DEPARTMENT";

    if (deptLogoTex.id != 0) {
        float logoW = static_cast<float>(deptLogoTex.width);
        float logoH = static_cast<float>(deptLogoTex.height);
        float logoX = (GetScreenWidth() - logoW) / 2.0f;
        float logoY = (GetScreenHeight() - logoH) / 2.0f;

        DrawCenteredText(text1, static_cast<int>(logoY - 50), 30, Fade(LIGHTGRAY, alpha));
        Rectangle srcRec = { 0, 0, logoW, logoH };
        Rectangle destRec = { logoX, logoY, logoW, logoH };
        DrawTexturePro(deptLogoTex, srcRec, destRec, { 0, 0 }, 0.0f, Fade(WHITE, alpha));
        DrawCenteredText(text2, static_cast<int>(logoY + logoH + 30), 30, Fade(WHITE, alpha));
    } else {
        DrawCenteredText(text1, GetScreenHeight() / 2 - 50, 30, Fade(LIGHTGRAY, alpha));
        DrawCenteredText(text2, GetScreenHeight() / 2 + 10, 30, Fade(WHITE, alpha));
    }
}

void UIManager::DrawStory(Texture2D storyTex, Texture2D zombieIdleSheet) const {
    Rectangle src = { 0, 0, static_cast<float>(storyTex.width), static_cast<float>(storyTex.height) };
    Rectangle dest = { 0, 0, static_cast<float>(GetScreenWidth()), static_cast<float>(GetScreenHeight()) };
    DrawTexturePro(storyTex, src, dest, { 0, 0 }, 0.0f, WHITE);

    Vector2 mousePos = GetMousePosition();
    Rectangle btnVideoTopRight = { static_cast<float>(GetScreenWidth()) - 250.0f, 40.0f, 200.0f, 50.0f };
    bool isHoveringVideo = CheckCollisionPointRec(mousePos, btnVideoTopRight);

    DrawRectangleRec(btnVideoTopRight, isHoveringVideo ? LIGHTGRAY : DARKGRAY);
    DrawRectangleLinesEx(btnVideoTopRight, 2, isHoveringVideo ? WHITE : GRAY);

    int vTextWidth = MeasureText("PLAY VIDEO", 20);
    DrawText("PLAY VIDEO",
             btnVideoTopRight.x + (btnVideoTopRight.width / 2) - (vTextWidth / 2),
             btnVideoTopRight.y + 15, 20, isHoveringVideo ? BLACK : WHITE);

    // Animated idle zombie in the bottom-left corner
    constexpr int idleFrames = 6;
    constexpr float zScale = 3.0f;
    int currentZombieFrame = static_cast<int>(GetTime() * 6.0f) % idleFrames;
    float zFrameWidth = static_cast<float>(zombieIdleSheet.width) / idleFrames;
    float zTotalHeight = static_cast<float>(zombieIdleSheet.height);

    Rectangle zSrcRec = { currentZombieFrame * zFrameWidth, 0, zFrameWidth, zTotalHeight };
    float zDestHeight = zTotalHeight * zScale;
    Rectangle zDestRec = { 0.1f, static_cast<float>(GetScreenHeight()) - zDestHeight - 1.0f,
                           zFrameWidth * zScale, zDestHeight };
    DrawTexturePro(zombieIdleSheet, zSrcRec, zDestRec, { 0, 0 }, 0.0f, WHITE);

    float blinkAlpha = (sinf(GetTime() * 6.0f) + 1.0f) / 2.0f;
    DrawCenteredText("PRESS [ENTER] TO RETURN TO MENU", GetScreenHeight() - 60, 24, Fade(GRAY, blinkAlpha));
}

void UIManager::DrawLobby(const std::string& ipInput, bool typingIp) const {
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    Vector2 mousePos = GetMousePosition();

    DrawCenteredText("MULTIPLAYER LOBBY", sh / 2 - 150, 50, MAROON);

    Rectangle hostBtn = { sw / 2.0f - 180, sh / 2.0f - 70, 360, 50 };
    bool hHover = CheckCollisionPointRec(mousePos, hostBtn);
    DrawRectangleRec(hostBtn, hHover ? MAROON : DARKGRAY);
    DrawRectangleLinesEx(hostBtn, 2, hHover ? RED : GRAY);
    DrawText("HOST GAME (Create Server)",
             hostBtn.x + 180 - MeasureText("HOST GAME (Create Server)", 20) / 2, hostBtn.y + 15, 20, WHITE);

    Rectangle joinBtn = { sw / 2.0f - 180, sh / 2.0f, 360, 50 };
    bool jHover = CheckCollisionPointRec(mousePos, joinBtn);
    DrawRectangleRec(joinBtn, jHover ? DARKGREEN : DARKGRAY);
    DrawRectangleLinesEx(joinBtn, 2, jHover ? LIME : GRAY);
    DrawText("JOIN GAME (Connect to IP)",
             joinBtn.x + 180 - MeasureText("JOIN GAME (Connect to IP)", 20) / 2, joinBtn.y + 15, 20, WHITE);

    DrawText("Server IP:", sw / 2.0f - 150, sh / 2.0f + 85, 20, DARKGRAY);
    Rectangle ipBox = { sw / 2.0f - 40, sh / 2.0f + 75, 200, 40 };
    DrawRectangleRec(ipBox, typingIp ? LIGHTGRAY : RAYWHITE);
    DrawRectangleLinesEx(ipBox, 2, typingIp ? RED : GRAY);
    DrawText(ipInput.c_str(), ipBox.x + 10, ipBox.y + 10, 20, DARKGRAY);

    Rectangle backBtn = { sw / 2.0f - 100, sh / 2.0f + 160, 200, 50 };
    bool bHover = CheckCollisionPointRec(mousePos, backBtn);
    DrawRectangleRec(backBtn, bHover ? GRAY : DARKGRAY);
    DrawRectangleLinesEx(backBtn, 2, bHover ? RED : GRAY);
    DrawText("BACK TO MENU",
             backBtn.x + 100 - MeasureText("BACK TO MENU", 20) / 2, backBtn.y + 15, 20, WHITE);
}
