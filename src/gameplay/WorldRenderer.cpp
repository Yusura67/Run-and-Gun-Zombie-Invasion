// WorldRenderer.cpp
#include "core/Game.h"
#include <cmath>
#include <rlgl.h>

void Game::DrawWorld() {
    // 1. วาดพื้น Platforms
    for (const auto& pad : platforms) {
        DrawRectangleRec(pad, GRAY);
    }

    // 2. วาดโครงสร้างเสาฐานราก
    for (float stripesX = 3730.0f; stripesX < 9600.0f; stripesX += 400.0f) {
        DrawRectangle(stripesX, 500, 60, 200, DARKGRAY);
    }

    // วาด Projectiles
    for (auto& b : bullets) {
        b.Draw(assets);
    }
    
    // วาดศัตรู (Enemies)
    for (auto& e : enemies) {
        e.Draw(assets);
    }

    // วาด Demon Flying
    for (auto& fd : flyingDemons) {
        fd.Draw(assets);
    }

    // วาดเลือด
    for (const auto& blood : bloodEffects) {
        blood.Draw(assets);
    }

    // วาดวงระเบิด (AoE Explosion)
    for (const auto& exp : explosions) {
        exp.Draw(assets);
    }

    // วาดไอเทมบนพื้น (Dropped Items)
    for (auto& item : items) {
        item.Draw(assets);
    }

    for (const auto& ft : floatingTexts) {
        ft.Draw();
    }

    // ---------------------------------------------------------
    // วาดบอส (Boss Render)
    // ---------------------------------------------------------
    if (!isPhase3Escape && (boss.active || currentCutscene == CutsceneType::INTRO || currentCutscene == CutsceneType::PHASE2 || boss.state == BossState::DEAD)) {
        // 🟢 เปลี่ยนมาเรียกฟังก์ชันนี้บรรทัดเดียว พร้อมส่งสถานะคัตซีนเข้าไปครับ
        boss.Draw(assets, currentCutscene == CutsceneType::PHASE2, cutsceneTimer);
    }

    // วาดจุดสิ้นสุดด่าน (เมื่อบอสตาย)
    if (boss.state == BossState::DEAD) {
        DrawRectangleRec(goal, Fade(LIME, 0.5f));
    }

    // วาดกล่องไม้ (Crates)
    for (auto& c : crates) {
        c.Draw(assets);
    }

    // ใน Game::DrawWorld()
    if (currentCutscene == CutsceneType::AIRPLANE_DROP) {
    // 1. วาดเอฟเฟกต์ไฟ
    DrawTextureEx(assets.planeFireTex[planeFireFrame], {airplaneX + 35, airplaneY + 30}, 0.0f, 0.8f, WHITE);

    // 2. วาดตัวเครื่องบิน
    DrawTexture(assets.airplaneTex, airplaneX, airplaneY, WHITE);

    // 3. วาดคนขับ
    DrawTexture(assets.pilotTex[pilotFrame], airplaneX + 75, airplaneY - 10, WHITE);
    }

    // ---------------------------------------------------------
    // วาดเครื่องบินกู้ภัย (Phase 3 Escape)
    // ---------------------------------------------------------
    if (isPhase3Escape && escapePlaneState > 0) {
        Texture2D planeTex = assets.airplaneTex;
        Texture2D fireTex = assets.planeFireTex[planeFireFrame];
        Texture2D pilotTex = assets.pilotTex[escapePilotFrame];

        if (escapePlaneState == 1) { 
            // Phase บินสวนมา: บินถอยหลังหันหน้ามาทางซ้าย (Flip)
            DrawTexturePro(planeTex, { 0, 0, -(float)planeTex.width, (float)planeTex.height }, 
                           { escapePlaneX, escapePlaneY, (float)planeTex.width, (float)planeTex.height }, 
                           {0, 0}, 0.0f, WHITE);
            
            float pilotOffsetNewX = (float)planeTex.width - 75.0f - (float)pilotTex.width;
            DrawTexturePro(pilotTex, { 0, 0, -(float)pilotTex.width, (float)pilotTex.height }, 
                           { escapePlaneX + pilotOffsetNewX, escapePlaneY - 10.0f, (float)pilotTex.width, (float)pilotTex.height }, 
                           {0, 0}, 0.0f, WHITE);

            float fireOffsetNewX = (float)planeTex.width - 35.0f - (float)fireTex.width;
            DrawTexturePro(fireTex, { 0, 0, -(float)fireTex.width, (float)fireTex.height }, 
                           { escapePlaneX + fireOffsetNewX, escapePlaneY + 30.0f, (float)fireTex.width, (float)fireTex.height }, 
                           {0, 0}, 0.0f, WHITE);
        } 
        else { 
            // 🎯 Phase จอดรอที่เส้นชัย (จอดหันหน้าไปทางซ้าย เตรียมหนี!)
            // Flip ทั้งเครื่องบิน คนขับ และไฟ เพื่อให้หันซ้ายทั้งหมด
            DrawTexturePro(planeTex, { 0, 0, -(float)planeTex.width, (float)planeTex.height }, 
                           { escapePlaneX, escapePlaneY, (float)planeTex.width, (float)planeTex.height }, 
                           {0, 0}, 0.0f, WHITE);
            
            float pilotOffsetNewX = (float)planeTex.width - 75.0f - (float)pilotTex.width;
            DrawTexturePro(pilotTex, { 0, 0, -(float)pilotTex.width, (float)pilotTex.height }, 
                           { escapePlaneX + pilotOffsetNewX, escapePlaneY - 10.0f, (float)pilotTex.width, (float)pilotTex.height }, 
                           {0, 0}, 0.0f, WHITE);
            
            float fireOffsetNewX = (float)planeTex.width - 35.0f - (float)fireTex.width;
            DrawTexturePro(fireTex, { 0, 0, -(float)fireTex.width, (float)fireTex.height }, 
                           { escapePlaneX + fireOffsetNewX, escapePlaneY + 30.0f, (float)fireTex.width, (float)fireTex.height }, 
                           {0, 0}, 0.0f, WHITE);
        }
    }

    // วาดผู้เล่น (Player Render)
    player.Draw(assets);

    if (player2.isAlive) {
        player2.Draw(assets); 
    }

    // ---------------------------------------------------------
    // Phase 3 (Joke Boss) Render
    // ---------------------------------------------------------
    if (currentCutscene == CutsceneType::PHASE3_INTRO || isPhase3Escape) {
        Texture2D tex = friendRedEye ? assets.friendRedEyeTex : assets.friendTex;
        
        float dWidth = tex.width * friendScale;
        float dHeight = tex.height * friendScale;
        Rectangle src = { 0, 0, (float)tex.width, (float)tex.height };
        Rectangle dest = { friendX, friendY, dWidth, dHeight };
        Vector2 origin = { dWidth / 2.0f, dHeight / 2.0f }; 
        
        // Shake Effect 
        if (isPhase3Escape) {
            dest.x += GetRandomValue(-10, 10);
            dest.y += GetRandomValue(-10, 10);
        }
        
        DrawTexturePro(tex, src, dest, origin, 0.0f, WHITE);
    }
}

