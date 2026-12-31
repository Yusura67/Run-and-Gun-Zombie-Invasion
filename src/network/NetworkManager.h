// NetworkManager.h
#pragma once
#include <string>
#include <vector>

struct _ENetHost;
struct _ENetPeer;

enum class PacketType : int {
    PlayerSync = 0,
    ItemDestroyed = 1,
    ItemSpawn = 2,
    EnemySync = 3
};

struct NetItemSpawn {
    float x = 0.0f;
    float y = 0.0f;
    int type = 0;
    int id = 0;
};

struct NetEnemyData {
    int id = 0;
    float x = 0.0f;
    float y = 0.0f;
    bool facingRight = true;
    bool active = false;
    int hp = 0;
    int state = 0;
    int currentFrame = 0;
};

struct GamePacket {
    PacketType packetType = PacketType::PlayerSync;

    // Player sync fields (PacketType::PlayerSync)
    float x = 0.0f;
    float y = 0.0f;
    bool facingRight = true;
    float rotation = 0.0f;
    int weaponType = 0;
    bool isMoving = false;
    bool isGrounded = false;
    int currentLegFrame = 0;
    bool isAlive = false;
    bool justShot = false;

    // Item fields (PacketType::ItemDestroyed, PacketType::ItemSpawn)
    int targetId = 0;
    float itemX = 0.0f;
    float itemY = 0.0f;
    int itemType = 0;

    // Enemy sync fields (PacketType::EnemySync)
    int enemyId = 0;
    float enemyX = 0.0f;
    float enemyY = 0.0f;
    bool enemyFacingRight = true;
    bool enemyActive = false;
    int enemyHp = 0;
    int enemyState = 0;
    int enemyFrame = 0;
};

class NetworkManager {
public:
    GamePacket otherPlayer{};
    bool hasOtherPlayer = false;
    std::vector<int> itemsToDestroy;
    std::vector<NetItemSpawn> itemsToSpawn;
    std::vector<NetEnemyData> enemiesToSync;

    NetworkManager();
    bool Initialize();
    void Cleanup();

    bool CreateServer(int port, int maxClients);
    bool JoinServer(const std::string& ipAddress, int port);
    void Update();

    void SendPlayerSync(float x, float y, bool facingRight, float rotation, int weaponType,
                        bool isMoving, bool isGrounded, int currentLegFrame, bool isAlive, bool justShot);
    void SendItemDestroyed(int itemId);
    void SendItemSpawn(float x, float y, int type, int id);
    void SendEnemySync(int id, float x, float y, bool facingRight, bool active,
                       int hp, int state, int currentFrame);

private:
    _ENetHost* host = nullptr;
    _ENetPeer* peer = nullptr;
};
