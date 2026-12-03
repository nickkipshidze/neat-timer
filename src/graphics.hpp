#pragma once

#include <string>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "geometry.hpp"

struct Label {
    SDL_Texture *texture = nullptr;
    TTF_Font *font = nullptr;
    SDL_FPoint position = {0, 0};
    SDL_FPoint size = {0, 0};
    std::string text = "";
    SDL_Color color;
    float scale = 1.0f;

    Label(SDL_Renderer *renderer, TTF_Font *font, SDL_FPoint position, std::string text, SDL_Color color);

    ~Label();

    void update(SDL_Renderer *renderer);

    void render(SDL_Renderer *renderer);
};

class Button {
    public:
        Geometry background;
        Label label;
        SDL_FRect rect;

        SDL_FColor color_inactive, color_hover, color_active;

        bool hover = false;
        bool pushed = false;
        bool active = false;

        SDL_Cursor *cursor_default = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_DEFAULT);
        SDL_Cursor *cursor_pointer = SDL_CreateSystemCursor(SDL_SYSTEM_CURSOR_POINTER);

        Button(SDL_Renderer *renderer, TTF_Font *font, SDL_FRect rect, float radius, int segments, std::string text, float text_scale, SDL_Color color_text, SDL_FColor color_inactive, SDL_FColor color_hover, SDL_FColor color_active);

        ~Button();

        void update(SDL_Renderer *renderer, SDL_Event event);
        void render(SDL_Renderer *renderer);
};
