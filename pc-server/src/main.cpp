#include "websocket.hpp"
#include "gamepad.hpp"
#include <iostream>
#include <thread>
#include <chrono>

int main(int argc, char* argv[]) {
    WebsocketServer ws(8080);
    ws.start();

    GamepadManager gm;
    if (!gm.init()) {
        return -1;
    }

    std::cout << "Server running. Press Ctrl+C to stop." << std::endl;

    bool running = true;
    while (running) {
        gm.update(ws);
        std::this_thread::sleep_for(std::chrono::milliseconds(1)); // ~1ms polling
    }

    ws.stop();
    return 0;
}
