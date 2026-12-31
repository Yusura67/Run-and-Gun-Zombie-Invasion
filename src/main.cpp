// main.cpp
#include "core/Game.h"
#include "network/NetworkManager.h"
#include "network/NetworkSync.h"

int main() {
    NetworkManager net;
    if (!net.Initialize()) return 1;

    Game game;

    while (!game.ShouldClose()) {
        NetworkSync::HandleLobbyRequests(game, net);
        net.Update();

        size_t oldItemCount = game.items.size();
        size_t oldEnemyCount = game.enemies.size();

        game.Update();
        NetworkSync::SyncFrame(game, net, oldItemCount, oldEnemyCount);
        game.Draw();
    }

    game.Close();
    net.Cleanup();
    return 0;
}
