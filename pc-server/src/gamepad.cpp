#include "gamepad.hpp"
#include "websocket.hpp"
#include <iostream>

GamepadManager::GamepadManager() {
}

GamepadManager::~GamepadManager() {
    for (auto c : controllers) {
        SDL_GameControllerClose(c);
    }
    SDL_QuitSubSystem(SDL_INIT_GAMECONTROLLER);
}

bool GamepadManager::init() {
    if (SDL_Init(SDL_INIT_GAMECONTROLLER) < 0) {
        std::cerr << "SDL could not initialize! SDL_Error: " << SDL_GetError() << std::endl;
        return false;
    }
    return true;
}

void GamepadManager::addController(int index) {
    if (SDL_IsGameController(index)) {
        SDL_GameController* controller = SDL_GameControllerOpen(index);
        if (controller) {
            controllers.push_back(controller);
            std::cout << "Controller connected: " << SDL_GameControllerName(controller) << std::endl;
        }
    }
}

void GamepadManager::removeController(SDL_JoystickID id) {
    for (auto it = controllers.begin(); it != controllers.end(); ++it) {
        if (SDL_JoystickInstanceID(SDL_GameControllerGetJoystick(*it)) == id) {
            std::cout << "Controller disconnected" << std::endl;
            SDL_GameControllerClose(*it);
            controllers.erase(it);
            break;
        }
    }
}

void GamepadManager::update(WebsocketServer& ws) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_CONTROLLERDEVICEADDED) {
            addController(e.cdevice.which);
        } else if (e.type == SDL_CONTROLLERDEVICEREMOVED) {
            removeController(e.cdevice.which);
        } else if (e.type == SDL_CONTROLLERBUTTONDOWN || e.type == SDL_CONTROLLERBUTTONUP) {
            InputPacket pkt;
            pkt.type = INPUT_BUTTON;
            pkt.code = e.cbutton.button;
            pkt.value = (e.type == SDL_CONTROLLERBUTTONDOWN) ? 1 : 0;
            ws.broadcast(pkt);
        } else if (e.type == SDL_CONTROLLERAXISMOTION) {
            InputPacket pkt;
            pkt.type = INPUT_AXIS;
            pkt.code = e.caxis.axis;
            pkt.value = e.caxis.value; // -32768 to 32767
            ws.broadcast(pkt);
        }
    }
}
