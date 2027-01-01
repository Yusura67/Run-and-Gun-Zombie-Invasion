// WorldRenderer.cpp
#include "core/Game.h"

void Game::DrawWorld() {
    for (const auto& pad : platforms) {
        DrawRectangleRec(pad, GRAY);
    }

    // Support pillars under the gauntlet and boss arena
    for (float stripesX = 3730.0f; stripesX < 9600.0f; stripesX += 400.0f) {
        DrawRectangle(stripesX, 500, 60, 200, DARKGRAY);
    }

    for (const auto& b : bullets) b.Draw(assets);
    for (const auto& e : enemies) e.Draw(assets);
    for (const auto& fd : flyingDemons) fd.Draw(assets);
    for (const auto& blood : bloodEffects) blood.Draw(assets);
    for (const auto& exp : explosions) exp.Draw(assets);
    for (const auto& item : items) item.Draw(assets);
    for (const auto& ft : floatingTexts) ft.Draw();

    if (!isPhase3Escape && (boss.active || currentCutscene == CutsceneType::INTRO ||
        currentCutscene == CutsceneType::PHASE2 || boss.state == BossState::DEAD)) {
        boss.Draw(assets, currentCutscene == CutsceneType::PHASE2, cutsceneTimer);
    }

    if (boss.state == BossState::DEAD) {
        DrawRectangleRec(goal, Fade(LIME, 0.5f));
    }

    for (const auto& c : crates) c.Draw(assets);

    // Intro drop airplane
    if (currentCutscene == CutsceneType::AIRPLANE_DROP) {
        DrawTextureEx(assets.planeFireTex[planeFireFrame], { airplaneX + 35, airplaneY + 30 }, 0.0f, 0.8f, WHITE);
        DrawTexture(assets.airplaneTex, airplaneX, airplaneY, WHITE);
        DrawTexture(assets.pilotTex[pilotFrame], airplaneX + 75, airplaneY - 10, WHITE);
    }

    // Rescue airplane (Phase 3 escape, flipped to face left)
    if (isPhase3Escape && escapePlaneState > 0) {
        Texture2D planeTex = assets.airplaneTex;
        Texture2D fireTex = assets.planeFireTex[planeFireFrame];
        Texture2D pilotTex = assets.pilotTex[escapePilotFrame];

        DrawTexturePro(planeTex, { 0, 0, -static_cast<float>(planeTex.width), static_cast<float>(planeTex.height) },
                       { escapePlaneX, escapePlaneY, static_cast<float>(planeTex.width), static_cast<float>(planeTex.height) },
                       { 0, 0 }, 0.0f, WHITE);

        float pilotOffsetX = static_cast<float>(planeTex.width) - 75.0f - static_cast<float>(pilotTex.width);
        DrawTexturePro(pilotTex, { 0, 0, -static_cast<float>(pilotTex.width), static_cast<float>(pilotTex.height) },
                       { escapePlaneX + pilotOffsetX, escapePlaneY - 10.0f, static_cast<float>(pilotTex.width), static_cast<float>(pilotTex.height) },
                       { 0, 0 }, 0.0f, WHITE);

        float fireOffsetX = static_cast<float>(planeTex.width) - 35.0f - static_cast<float>(fireTex.width);
        DrawTexturePro(fireTex, { 0, 0, -static_cast<float>(fireTex.width), static_cast<float>(fireTex.height) },
                       { escapePlaneX + fireOffsetX, escapePlaneY + 30.0f, static_cast<float>(fireTex.width), static_cast<float>(fireTex.height) },
                       { 0, 0 }, 0.0f, WHITE);
    }

    player.Draw(assets);
    if (player2.isAlive) {
        player2.Draw(assets);
    }

    // Final boss (Phase 3)
    if (currentCutscene == CutsceneType::PHASE3_INTRO || isPhase3Escape) {
        Texture2D tex = friendRedEye ? assets.friendRedEyeTex : assets.friendTex;
        float dWidth = tex.width * friendScale;
        float dHeight = tex.height * friendScale;
        Rectangle src = { 0, 0, static_cast<float>(tex.width), static_cast<float>(tex.height) };
        Rectangle dest = { friendX, friendY, dWidth, dHeight };
        Vector2 origin = { dWidth / 2.0f, dHeight / 2.0f };

        if (isPhase3Escape) {
            dest.x += GetRandomValue(-10, 10);
            dest.y += GetRandomValue(-10, 10);
        }

        DrawTexturePro(tex, src, dest, origin, 0.0f, WHITE);
    }
}
