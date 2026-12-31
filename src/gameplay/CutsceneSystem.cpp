// CutsceneSystem.cpp
#include "core/Game.h"
#include <cmath>

void Game::UpdateAirplaneIntro() {
    // เอฟเฟคไฟท้ายเครื่องบิน
    planeFireTimer++;
    if (planeFireTimer >= 4) {
        planeFireTimer = 0;
        planeFireFrame++;
        if (planeFireFrame >= 7) planeFireFrame = 0;
    }

    // =================================================================
    // ระบบผู้เล่น คำนวณแยกอิสระ ร่วงพื้นและกินน้ำตามเวลาของตัวเอง
    // =================================================================
    if (airplanePhase > 0) { // เริ่มคำนวณหลังจากเครื่องบินปล่อยตัวแล้ว
        // ลอจิกฟิสิกส์ตอนร่วงหล่นสู่พื้น
        if (!player.isGrounded && !player.isDrinking) {
            player.velocityY += gravity;
            player.y += player.velocityY;
            
            for (const auto& box : platforms) {
                float footCheckWidth = player.width * 0.6f;
                float footCheckX = player.x + (player.width * 0.2f);
                bool isInsideX = (footCheckX + footCheckWidth > box.x) && (footCheckX < box.x + box.width);
                
                if (isInsideX && (player.y + player.height >= box.y) && player.velocityY >= 0) {
                    player.y = box.y - player.height;
                    player.velocityY = 0;
                    player.isGrounded = true;
                    
                    // แตะพื้นปุ๊บ เปิดโหมดกินน้ำทันที
                    player.isDrinking = true;
                    player.currentDrinkFrame = 0;
                    player.drinkFrameCounter = 0;
                    break;
                }
            }
        }
    }

    // =================================================================
    // ลอจิกควบคุมแอนิเมชันกินน้ำ 13 ภาพ 
    // =================================================================
    if (player.isDrinking) {
        player.drinkFrameCounter++;
        
        // ระบบหน่วงเวลาเฟรม
        int delayTarget = 5; // ความเร็วภาพปกติ
        
        if (player.currentDrinkFrame == 7) {
            delayTarget = 60; // ภาพที่ 8 ค้างนาน 1 วินาที (60 เฟรม)
        } 
        else if (player.currentDrinkFrame == 12) {
            delayTarget = 30; // ภาพที่ 13 ค้างไว้สักพักก่อนสลับเป็นตัวปกติ
        }
        
        if (player.drinkFrameCounter >= delayTarget) {
            player.drinkFrameCounter = 0;
            player.currentDrinkFrame++;
            
            if (player.currentDrinkFrame >= 13) {
                player.isDrinking = false; // กินน้ำเสร็จสิ้น กลับสู่ร่างปกติ
            }
        }
    }

    // =================================================================
    // [ระบบเครื่องบิน] ควครองจังหวะตัวเอง
    // =================================================================
    if (airplanePhase == 0) {
        // [Phase 0: บินลงมาส่ง]
        airplaneY += 5.0f;
        player.y = airplaneY + 20.0f;
        player.x = airplaneX + 40.0f; 

        if (airplaneY >= 150.0f) {
            pilotTimer = 0;
            airplanePhase = 2;
        }
    }
    else if (airplanePhase == 2) {
        // จำลองแรงยกและแรงลม (ร่อนไปข้างหน้าช้าๆ + สั่นขึ้นลง)
        airplaneX += 0.5f; // ปรับความเร็วเครื่องบินร่อนไปข้างหน้า
        
        // ใช้สมการ Sine Wave สร้างจังหวะขึ้นลง
        airplaneY += sinf(GetTime() * 12.0f) * 0.6f; 

        pilotTimer++;
        if (pilotTimer == 20) pilotFrame = 1; 
        else if (pilotTimer == 40) pilotFrame = 2; // ชูนิ้วโป้งยิ้ม
        else if (pilotTimer == 120) { 
            pilotFrame = 0;
            airplanePhase = 3;

            // สั่งเล่นเสียงเร่งเครื่องบิน
            PlaySound(assets.airplaneDepartSound);
        }
    }

    else if (airplanePhase == 3) {
        // [Phase 3: บินเฉียงเชิดหัวออกนอกจอ]
        airplaneX += 10.0f;
        airplaneY -= 6.0f;

        if (airplaneY < -500.0f) { 
            currentCutscene = CutsceneType::NONE; // เครื่องบินลับตาไป จบคัตซีน คืนอิสระให้คนเล่น
        }
    }
}

