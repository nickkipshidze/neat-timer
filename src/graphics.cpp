#include <string>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "graphics.hpp"

Label::Label(
    SDL_Renderer *renderer,
    TTF_Font *font,
    SDL_FPoint position,
    std::string text,
    SDL_Color color
) : font(font), position(position), text(text), color(color) {
    this->update(renderer);
}

Label::~Label() {
    SDL_DestroyTexture(this->texture);
    this->texture = nullptr;
    this->font = nullptr;
}

void Label::update(SDL_Renderer *renderer) {
    SDL_Surface *surface = TTF_RenderText_Solid(font, this->text.c_str(), this->text.size(), color);
    if (this->texture) SDL_DestroyTexture(this->texture);
    this->texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_DestroySurface(surface);
    surface = nullptr;
    this->size.x = this->texture->w * scale;
    this->size.y = this->texture->h * scale;
}

void Label::render(SDL_Renderer *renderer) {
    SDL_FRect dstrect = {
        this->position.x,
        this->position.y,
        (float)this->texture->w*this->scale,
        (float)this->texture->h*this->scale
    };
    SDL_RenderTexture(renderer, this->texture, nullptr, &dstrect);
}

Button::Button(
    SDL_Renderer *renderer,
    TTF_Font *font,
    SDL_FRect rect,
    float radius,
    int segments,
    std::string text,
    float text_scale,
    SDL_Color color_text,
    SDL_FColor color_inactive,
    SDL_FColor color_hover,
    SDL_FColor color_active
) : label(renderer, font, {rect.x, rect.y}, text, color_text),
    rect(rect),
    color_inactive(color_inactive),
    color_hover(color_hover),
    color_active(color_active) {
    if (!this->cursor_default || !this->cursor_pointer) SDL_Log("%s", SDL_GetError());
    this->background = create_rect_rounded(this->rect, radius, segments, color_inactive);
    this->label.scale = text_scale;
}

Button::~Button() {
    SDL_DestroyCursor(this->cursor_default);
    SDL_DestroyCursor(this->cursor_pointer);
}

void Button::update(SDL_Renderer *renderer, SDL_Event event) {
    this->label.update(renderer);
    this->label.position.x = this->rect.x + this->rect.w/2.0f - this->label.size.x/2.0f;
    this->label.position.y = this->rect.y + this->rect.h/2.0f - this->label.size.y/2.0f;

    if (event.type == SDL_EVENT_MOUSE_MOTION) {
        if (event.motion.x > rect.x && event.motion.x < rect.x+rect.w && event.motion.y > rect.y && event.motion.y < rect.y+rect.h) {
            this->hover = true;
            this->background.recolor(this->color_hover);
            SDL_SetCursor(this->cursor_pointer);
        } else if (this->hover == true){
            this->hover = false;
            this->background.recolor(this->color_inactive);
            SDL_SetCursor(this->cursor_default);
        }
    }
    if (event.type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
        if (event.button.button == SDL_BUTTON_LEFT && this->hover && !this->pushed) {
            this->pushed = true;
            this->background.recolor(this->color_active);
            SDL_SetCursor(this->cursor_pointer);
        }
    }
    if (event.type == SDL_EVENT_MOUSE_BUTTON_UP) {
        if (event.button.button == SDL_BUTTON_LEFT && this->hover && this->pushed) {
            this->active = true;
            this->pushed = false;
            this->background.recolor(this->color_hover);
            SDL_SetCursor(this->cursor_pointer);
        }
    }
}

void Button::render(SDL_Renderer *renderer) {
    this->active = false;
    this->background.render(renderer);
    this->label.render(renderer);
}
