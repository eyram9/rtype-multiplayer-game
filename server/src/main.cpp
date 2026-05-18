#include "GameServer.hpp"
#include <iostream>
#include <csignal>

GameServer* g_server = nullptr;

void signalHandler(int) {
    if (g_server) g_server->stop();
    std::cout << "Server stopped." << std::endl;
    exit(0);
}

int main() {
    signal(SIGINT, signalHandler);
    GameServer server(4242);
    g_server = &server;
    server.start();
    std::cout << "Server running on port 4242... on vera" << std::endl;
    while (true) pause();
    return 0;
}
