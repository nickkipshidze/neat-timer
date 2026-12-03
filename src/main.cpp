#include <vector>
#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "conf.hpp"

struct Geometry {
    std::vector<SDL_Vertex> vertices;
    std::vector<int> indices;

    void render(SDL_Renderer *renderer) {
        SDL_RenderGeometry(renderer, nullptr, this->vertices.data(), this->vertices.size(), this->indices.data(), this->indices.size());
    }
};

struct Label {
    SDL_Texture *texture = nullptr;
    TTF_Font *font = nullptr;
    SDL_FPoint position = {0, 0};
    SDL_FPoint size = {0, 0};
    std::string text = "";
    SDL_Color color;
    float scale = 1.0f;

    Label(SDL_Renderer *renderer, TTF_Font *font, SDL_FPoint position, std::string text, SDL_Color color) : font(font), position(position), text(text), color(color) {
        this->update(renderer);
    }

    ~Label() {
        SDL_DestroyTexture(this->texture);
        this->texture = nullptr;
        this->font = nullptr;
    }

    void update(SDL_Renderer *renderer) {
        SDL_Surface *surface = TTF_RenderText_Solid(font, this->text.c_str(), this->text.size(), color);
        if (this->texture) SDL_DestroyTexture(this->texture);
        this->texture = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_DestroySurface(surface);
        surface = nullptr;
        this->size.x = this->texture->w * scale;
        this->size.y = this->texture->h * scale;
    }

    void render(SDL_Renderer *renderer) {
        SDL_FRect dstrect = {
            this->position.x,
            this->position.y,
            (float)this->texture->w*this->scale,
            (float)this->texture->h*this->scale
        };
        SDL_RenderTexture(renderer, this->texture, nullptr, &dstrect);
    }
};

Geometry create_circle(SDL_FPoint position, float radius, int segments, SDL_FColor color) {
    Geometry geometry;
    geometry.vertices.push_back(SDL_Vertex{.position=position, .color=color, .tex_coord={0, 0}});
    for (int i{0}; i < segments; ++i) {
        float angle = 2.0f * SDL_PI_F / segments * i;
        geometry.vertices.push_back({.position={
            position.x + radius * SDL_cosf(angle),
            position.y + radius * SDL_sinf(angle)
        }, .color=color, .tex_coord={0, 0}});
        geometry.indices.push_back(0);
        geometry.indices.push_back(i+1);
        geometry.indices.push_back((i+1)%segments+1);
    }
    return geometry;
}

Geometry create_ring(SDL_FPoint position, float radius_inner, float radius_outer, int segments, SDL_FColor color) {
    Geometry geometry;
    for (int i{0}; i < segments; ++i) {
        float angle = 2.0f * SDL_PI_F / segments * i;
        geometry.vertices.push_back({.position={
            position.x + radius_inner * SDL_cosf(angle),
            position.y + radius_inner * SDL_sinf(angle)
        }, .color=color, .tex_coord={0, 0}});
        geometry.vertices.push_back({.position={
            position.x + radius_outer * SDL_cosf(angle),
            position.y + radius_outer * SDL_sinf(angle)
        }, .color=color, .tex_coord={0, 0}});
        geometry.indices.push_back(i*2); // Inner
        geometry.indices.push_back(i*2+1); // Outer
        geometry.indices.push_back((i*2+2)%(segments*2)+1); // Outer next
        geometry.indices.push_back(i*2); // Inner
        geometry.indices.push_back((i*2+2)%(segments*2)); // Inner next
        geometry.indices.push_back((i*2+2)%(segments*2)+1); // Outer next
    }
    return geometry;
}

Geometry create_ring_arc(SDL_FPoint position, float radius_inner, float radius_outer, float deg_start, float deg_end, int segments, SDL_FColor color) {
    Geometry geometry;
    for (int i{0}; i < segments; ++i) {
        float angle = ((deg_end-deg_start) / segments * i)+deg_start;
        geometry.vertices.push_back({.position={
            position.x + radius_inner * SDL_cosf(angle),
            position.y + radius_inner * SDL_sinf(angle)
        }, .color=color, .tex_coord={0, 0}});
        geometry.vertices.push_back({.position={
            position.x + radius_outer * SDL_cosf(angle),
            position.y + radius_outer * SDL_sinf(angle)
        }, .color=color, .tex_coord={0, 0}});
        geometry.indices.push_back(i*2); // Inner
        geometry.indices.push_back(i*2+1); // Outer
        geometry.indices.push_back(i*2+3); // Outer next
        geometry.indices.push_back(i*2); // Inner
        geometry.indices.push_back(i*2+2); // Inner next
        geometry.indices.push_back(i*2+3); // Outer next
    }
    geometry.vertices.push_back({.position={
        position.x + radius_inner * SDL_cosf(deg_end),
        position.y + radius_inner * SDL_sinf(deg_end)
    }, .color=color, .tex_coord={0, 0}});
    geometry.vertices.push_back({.position={
        position.x + radius_outer * SDL_cosf(deg_end),
        position.y + radius_outer * SDL_sinf(deg_end)
    }, .color=color, .tex_coord={0, 0}});
    return geometry;
}

bool initialize(SDL_Window *&window, SDL_Renderer *&renderer) {
    if (!SDL_Init(SDL_INIT_VIDEO)) return false;
    if (!TTF_Init()) {
        SDL_Quit();
        return false;
    }

    window = SDL_CreateWindow(conf::title, conf::window_size.x, conf::window_size.y, 0);
    if (!window) {
        TTF_Quit();
        SDL_Quit();
        return false;
    }

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) {
        SDL_DestroyWindow(window);
        TTF_Quit();
        SDL_Quit();
        return false;
    }

    SDL_SetRenderLogicalPresentation(renderer, conf::window_size.x, conf::window_size.y, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderVSync(renderer, 1);

    return true;
}

// Start dev 7:10 PM
int main(int, char *[]) {
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    
    if (!initialize(window, renderer)) {
        std::cerr << SDL_GetError() << std::endl;
        return -1;
    }

    TTF_Font *font_google_sans_regular = TTF_OpenFont("./assets/GoogleSans-Regular.ttf", 64);
    if (!font_google_sans_regular) std::cerr << SDL_GetError() << std::endl;

    Geometry progress = create_ring_arc({256, 256}, 190, 200, -SDL_PI_F/2, 2, 64, {0.69, 0.77, 1.00, 1});
    Geometry background = create_ring({256, 256}, 190, 200, 64, {0.23, 0.25, 0.31, 1});

    Label time(renderer, font_google_sans_regular, {256, 256}, "7:14", {206, 208, 217, 255});
    time.scale = 1;
    time.update(renderer);
    time.position.x = time.position.x - time.size.x/2.0f;
    time.position.y = time.position.y - time.size.y/2.0f;

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    if (event.key.scancode == SDL_SCANCODE_Q)
                        running = false;
                    break;
            }
        }

        SDL_SetRenderDrawColor(renderer, 44, 48, 61, 255);
        SDL_RenderClear(renderer);

        background.render(renderer);
        progress.render(renderer);

        time.render(renderer);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();

    return 0;
}
