// CutsceneSystem.cpp
#include "core/Game.h"
#include <cmath>

void Game::UpdateAirplaneIntro() {
    // Exhaust flame animation
    planeFireTimer++;
    if (planeFireTimer >= 4) {
        planeFireTimer = 0;
        planeFireFrame++;
        if (planeFireFrame >= 7) planeFireFrame = 0;
    }

    // Player drop physics after release from the airplane
    if (airplanePhase > 0 && !player.isGrounded && !player.isDrinking) {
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

                // Trigger 13-frame drinking intro animation on landing
                player.isDrinking = true;
                player.currentDrinkFrame = 0;
                player.drinkFrameCounter = 0;
                break;
            }
        }
    }

    // Drinking animation sequence (holds on frames 8 and 13 for pacing)
    if (player.isDrinking) {
        player.drinkFrameCounter++;

        int delayTarget = 5;
        if (player.currentDrinkFrame == 7) {
            delayTarget = 60;
        } else if (player.currentDrinkFrame == 12) {
            delayTarget = 30;
        }

        if (player.drinkFrameCounter >= delayTarget) {
            player.drinkFrameCounter = 0;
            player.currentDrinkFrame++;
            if (player.currentDrinkFrame >= 13) {
                player.isDrinking = false;
            }
        }
    }

    // Airplane sequence: 0 = descend, 2 = hover & thumbs-up, 3 = depart
    if (airplanePhase == 0) {
        airplaneY += 5.0f;
        player.y = airplaneY + 20.0f;
        player.x = airplaneX + 40.0f;

        if (airplaneY >= 150.0f) {
            pilotTimer = 0;
            airplanePhase = 2;
        }
    } else if (airplanePhase == 2) {
        airplaneX += 0.5f;
        airplaneY += sinf(GetTime() * 12.0f) * 0.6f;

        pilotTimer++;
        if (pilotTimer == 20) pilotFrame = 1;
        else if (pilotTimer == 40) pilotFrame = 2;
        else if (pilotTimer == 120) {
            pilotFrame = 0;
            airplanePhase = 3;
            PlaySound(assets.airplaneDepartSound);
        }
    } else if (airplanePhase == 3) {
        airplaneX += 10.0f;
        airplaneY -= 6.0f;

        if (airplaneY < -500.0f) {
            currentCutscene = CutsceneType::NONE;
        }
    }
}
