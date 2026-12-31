// NetworkSync.h
#pragma once
#include <cstddef>

class Game;
class NetworkManager;

namespace NetworkSync {
    void HandleLobbyRequests(Game& game, NetworkManager& net);
    void SyncFrame(Game& game, NetworkManager& net, size_t oldItemCount, size_t oldEnemyCount);
}
