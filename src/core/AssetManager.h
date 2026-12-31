// AssetManager.h
#pragma once
#include <raylib.h>
#include <vector>

class AssetManager {
public:
    // Player textures
    Texture2D bodyTex[7]{};
    Texture2D playerLegsIdle{};
    Texture2D playerLegsWalk[8]{};
    Texture2D playerLegsJump[3]{};
    Texture2D playerDrinkTex[13]{};
    Texture2D armPistolTex{};
    Texture2D armRpgTex{};

    // World & prop textures
    Texture2D bgTex{};
    Texture2D ammoBoxTex{};
    Texture2D medkitTex{};
    Texture2D coinTex{};
    Texture2D airplaneTex{};
    Texture2D pilotTex[3]{};
    Texture2D planeFireTex[7]{};
    Texture2D crateTex[4]{};
    Texture2D crateExpTex[12]{};

    // UI & story textures
    Texture2D profileTex{};
    Texture2D logoTex{};
    Texture2D splashLogoTex{};
    Texture2D storyTex{};

    // Projectile textures
    Texture2D pistolBulletTex[6]{};
    Texture2D rpgRocketTex{};
    Texture2D fireballTex[5]{};

    // Zombie textures
    Texture2D zombieWalkSheet{};
    Texture2D zombieIdleSheet{};
    Texture2D zombieAttackSheet{};
    Texture2D zombieHurtSheet{};
    Texture2D zombieDeathSheet{};

    // Flying demon textures
    Texture2D fdIdleTex{};
    Texture2D fdFlyingTex{};
    Texture2D fdAttackTex{};
    Texture2D fdHurtTex{};
    Texture2D fdDeathTex{};

    // Final boss textures
    Texture2D friendTex{};
    Texture2D friendRedEyeTex{};

    // Demon King boss frame sequences
    std::vector<Texture2D> bossIdleTex;
    std::vector<Texture2D> bossWalkTex;
    std::vector<Texture2D> bossCleaveTex;
    std::vector<Texture2D> bossTakeHitTex;
    std::vector<Texture2D> bossDeathTex;

    // VFX textures
    std::vector<Texture2D> bloodTex[5];
    Texture2D explosionTex{};

    // Pooled gunshot sounds for overlapping playback
    static constexpr int MAX_SHOOTS = 5;
    Sound shootSounds[MAX_SHOOTS]{};
    int currentShootIndex = 0;

    // Sound effects
    Sound hitSound{};
    Sound deathSound{};
    Sound crateBreakSound{};
    Sound crateHitSound{};
    Sound crateExpSound{};
    Sound pickupSound{};
    Sound reloadSound{};
    Sound playerHurtSound{};
    Sound bossWalkSound{};
    Sound bossCleaveSound{};
    Sound bossScreamSound{};
    Sound bossScream2Sound{};
    Sound warningSound{};
    Sound ironBodySound{};
    Sound emptyClickSound{};
    Sound rpgShootSound{};
    Sound rpgExplosionSound{};
    Sound coinPickupSound{};
    Sound ammoPickupSound{};
    Sound foodPickupSound{};
    Sound gameOverSound{};
    Sound demonFireSound{};
    Sound demonScreechSound{};
    Sound airplaneArriveSound{};
    Sound airplaneDepartSound{};
    Sound switchWeaponSound{};

    // Music streams
    Music menuMusic{};
    Music victoryMusic{};
    Music gameplayMusic{};
    Music bossMusic{};
    Music finalBossMusic{};
    Music storyMusic{};

    void LoadAll();
    void UnloadAll();
    void PlayShootSound();
};
