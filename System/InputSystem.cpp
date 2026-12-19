// System/InputSystem.cpp
#include "InputSystem.h"
#include <SDL2/SDL.h>
#include <algorithm>
#include <cstring>

void InputSystem::update() {
    if (currentKeys != nullptr && numKeys > 0) {
        int copyCount = (std::min<int>)(numKeys, static_cast<int>(SDL_NUM_SCANCODES));
        std::memcpy(prevKeys, currentKeys, static_cast<size_t>(copyCount) * sizeof(Uint8));
    }

    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quit = true;
        }
    }

    currentKeys = SDL_GetKeyboardState(&numKeys);
}

bool InputSystem::isKeyHeld(SDL_Scancode key) const {
    if (currentKeys == nullptr || key < 0 || key >= numKeys) return false;
    return currentKeys[key] != 0;
}

bool InputSystem::isKeyPressed(SDL_Scancode key) const {
    if (currentKeys == nullptr || key < 0 || key >= SDL_NUM_SCANCODES || key >= numKeys) return false;
    return prevKeys[key] == 0 && currentKeys[key] != 0;
}

bool InputSystem::isKeyReleased(SDL_Scancode key) const {
    if (currentKeys == nullptr || key < 0 || key >= SDL_NUM_SCANCODES || key >= numKeys) return false;
    return prevKeys[key] != 0 && currentKeys[key] == 0;
}

bool InputSystem::quitRequested() const {
    return quit;
}