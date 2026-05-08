#pragma once
#include <SDL2/SDL.h>
#include <vector>

class GamepadManager {
public:
    GamepadManager();
    ~GamepadManager();

    bool init();
    void update(class WebsocketServer& ws);

private:
    std::vector<SDL_GameController*> controllers;
    void addController(int index);
    void removeController(SDL_JoystickID id);
};
