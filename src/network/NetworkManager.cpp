// NetworkManager.cpp
#include <enet/enet.h>
#include "network/NetworkManager.h"
#include <cstring>
#include <iostream>

namespace {
    void SendPacket(ENetHost* host, ENetPeer* peer, const GamePacket& data, enet_uint32 flags) {
        if (!host) return;
        ENetPacket* packet = enet_packet_create(&data, sizeof(GamePacket), flags);
        if (!packet) return;

        if (peer) enet_peer_send(peer, 0, packet);
        else enet_host_broadcast(host, 0, packet);
    }
}

NetworkManager::NetworkManager() {
    otherPlayer.x = -1000.0f;
    otherPlayer.y = -1000.0f;
    otherPlayer.facingRight = true;
}

bool NetworkManager::Initialize() {
    if (enet_initialize() != 0) {
        std::cout << "[NETWORK] Error: Failed to initialize ENet!" << std::endl;
        return false;
    }
    return true;
}

void NetworkManager::Cleanup() {
    if (host) {
        enet_host_destroy(host);
        host = nullptr;
        peer = nullptr;
    }
    enet_deinitialize();
    std::cout << "[NETWORK] ENet shutdown gracefully." << std::endl;
}

bool NetworkManager::CreateServer(int port, int maxClients) {
    if (host) {
        enet_host_destroy(host);
        host = nullptr;
        peer = nullptr;
    }

    ENetAddress address{};
    address.host = ENET_HOST_ANY;
    address.port = static_cast<enet_uint16>(port);

    host = enet_host_create(&address, maxClients, 2, 0, 0);
    if (!host) {
        std::cout << "[SERVER] Error: Failed to create host!" << std::endl;
        return false;
    }
    std::cout << "[SERVER] Started successfully on port " << port << std::endl;
    return true;
}

bool NetworkManager::JoinServer(const std::string& ipAddress, int port) {
    if (host) {
        enet_host_destroy(host);
        host = nullptr;
        peer = nullptr;
    }

    host = enet_host_create(nullptr, 1, 2, 0, 0);
    if (!host) {
        std::cout << "[CLIENT] Error: Failed to create client host!" << std::endl;
        return false;
    }

    ENetAddress address{};
    enet_address_set_host(&address, ipAddress.c_str());
    address.port = static_cast<enet_uint16>(port);

    peer = enet_host_connect(host, &address, 2, 0);
    if (!peer) {
        std::cout << "[CLIENT] Error: Cannot initiate connection." << std::endl;
        return false;
    }

    // Wait up to 5 seconds for connection handshake
    ENetEvent event;
    if (enet_host_service(host, &event, 5000) > 0 && event.type == ENET_EVENT_TYPE_CONNECT) {
        std::cout << "[CLIENT] Success: Connected to server " << ipAddress << std::endl;
        hasOtherPlayer = true;
        return true;
    }

    enet_peer_reset(peer);
    peer = nullptr;
    std::cout << "[CLIENT] Error: Connection to " << ipAddress << " failed. Timeout!" << std::endl;
    return false;
}

void NetworkManager::Update() {
    if (!host) return;

    ENetEvent event;
    while (enet_host_service(host, &event, 0) > 0) {
        switch (event.type) {
            case ENET_EVENT_TYPE_CONNECT:
                hasOtherPlayer = true;
                std::cout << "[NETWORK] Someone joined the game!" << std::endl;
                break;

            case ENET_EVENT_TYPE_RECEIVE:
                if (event.packet->dataLength == sizeof(GamePacket)) {
                    GamePacket data{};
                    std::memcpy(&data, event.packet->data, sizeof(GamePacket));

                    switch (data.packetType) {
                        case PacketType::PlayerSync:
                            otherPlayer = data;
                            break;
                        case PacketType::ItemDestroyed:
                            itemsToDestroy.push_back(data.targetId);
                            break;
                        case PacketType::ItemSpawn:
                            itemsToSpawn.push_back({ data.itemX, data.itemY, data.itemType, data.targetId });
                            break;
                        case PacketType::EnemySync:
                            enemiesToSync.push_back({
                                data.enemyId, data.enemyX, data.enemyY, data.enemyFacingRight,
                                data.enemyActive, data.enemyHp, data.enemyState, data.enemyFrame
                            });
                            break;
                    }
                }
                enet_packet_destroy(event.packet);
                break;

            case ENET_EVENT_TYPE_DISCONNECT:
                hasOtherPlayer = false;
                std::cout << "[NETWORK] Someone left the game." << std::endl;
                event.peer->data = nullptr;
                break;

            case ENET_EVENT_TYPE_NONE:
                break;
        }
    }
}

void NetworkManager::SendPlayerSync(float x, float y, bool facingRight, float rotation, int weaponType,
                                    bool isMoving, bool isGrounded, int currentLegFrame, bool isAlive, bool justShot) {
    GamePacket data{};
    data.packetType = PacketType::PlayerSync;
    data.x = x;
    data.y = y;
    data.facingRight = facingRight;
    data.rotation = rotation;
    data.weaponType = weaponType;
    data.isMoving = isMoving;
    data.isGrounded = isGrounded;
    data.currentLegFrame = currentLegFrame;
    data.isAlive = isAlive;
    data.justShot = justShot;

    SendPacket(host, peer, data, ENET_PACKET_FLAG_UNSEQUENCED);
}

void NetworkManager::SendItemDestroyed(int itemId) {
    GamePacket data{};
    data.packetType = PacketType::ItemDestroyed;
    data.targetId = itemId;

    SendPacket(host, peer, data, ENET_PACKET_FLAG_RELIABLE);
}

void NetworkManager::SendItemSpawn(float x, float y, int type, int id) {
    GamePacket data{};
    data.packetType = PacketType::ItemSpawn;
    data.itemX = x;
    data.itemY = y;
    data.itemType = type;
    data.targetId = id;

    SendPacket(host, peer, data, ENET_PACKET_FLAG_RELIABLE);
}

void NetworkManager::SendEnemySync(int id, float x, float y, bool facingRight, bool active,
                                   int hp, int state, int currentFrame) {
    GamePacket data{};
    data.packetType = PacketType::EnemySync;
    data.enemyId = id;
    data.enemyX = x;
    data.enemyY = y;
    data.enemyFacingRight = facingRight;
    data.enemyActive = active;
    data.enemyHp = hp;
    data.enemyState = state;
    data.enemyFrame = currentFrame;

    SendPacket(host, peer, data, ENET_PACKET_FLAG_UNSEQUENCED);
}
