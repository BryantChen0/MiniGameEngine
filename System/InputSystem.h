// System/InputSystem.h
#pragma once
#include <SDL2/SDL.h>

class InputSystem {
private:
    const Uint8* currentKeys = nullptr;
    Uint8 prevKeys[SDL_NUM_SCANCODES] = {};
    int numKeys = 0;
    bool quit = false;

public:
    void update();
    bool isKeyHeld(SDL_Scancode key) const;
    bool isKeyPressed(SDL_Scancode key) const;
    bool isKeyReleased(SDL_Scancode key) const;
    bool quitRequested() const;
};