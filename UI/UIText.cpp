#include "UIText.h"
#include "../System/RenderSystem.h"
#include <SDL_ttf.h>
#include <string>

UIText::UIText(RenderSystem& renderSystem, const std::string& s, int x, int y, int length, int width)
    : text(s),
    renderer(renderSystem)
{
    rect = { x, y, length, width };
    setFont("Assets/Fonts/arial.ttf", 48);
    if (font) {
        setTexture(text);
    }
}

void UIText::render() {
    if (!texture) return;
    SDL_RenderCopy(renderer.getRenderer(), texture, nullptr, &rect);
}

void UIText::setFont(std::string fontPath, int fontSize) {
    if (font) {
        TTF_CloseFont(font);
        font = nullptr;
    }

    font = TTF_OpenFont(fontPath.c_str(), fontSize);
    if (!font) {
        SDL_Log("Font load failed (%s): %s", fontPath.c_str(), TTF_GetError());
    }
}

void UIText::setTexture(std::string newText) {
    if (!font) return;

    SDL_Color black = { 0, 0, 0, 255 };
    SDL_Surface* surface = TTF_RenderText_Solid(font, newText.c_str(), black);
    if (!surface) {
        SDL_Log("surface error: %s", TTF_GetError());
        return;
    }

    SDL_Texture* newTexture = SDL_CreateTextureFromSurface(renderer.getRenderer(), surface);
    SDL_FreeSurface(surface);

    if (!newTexture) {
        SDL_Log("CreateTexture failed: %s", SDL_GetError());
        return;
    }

    if (texture) {
        SDL_DestroyTexture(texture);
    }
    texture = newTexture;
}

void UIText::setText(std::string newText) {
    if (newText == text) return;

    text = newText;

    if (texture) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    if (font) {
        setTexture(text);
    }
}

UIText::~UIText() {
    if (texture) {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
    if (font) {
        TTF_CloseFont(font);
        font = nullptr;
    }
}