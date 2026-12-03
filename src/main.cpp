#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "conf.hpp"
#include "geometry.hpp"
#include "graphics.hpp"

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

    SDL_SetRenderLogicalPresentation(renderer, conf::logical_size.x, conf::logical_size.y, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderVSync(renderer, conf::vsync);

    return true;
}

// Start dev 7:10 PM
// Paused dev 8:58 PM
// Continue dev 9:13 PM
// Paused dev 11:13 PM
int main(int, char *[]) {
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    
    if (!initialize(window, renderer)) {
        SDL_Log("%s", SDL_GetError());
        return -1;
    }

    TTF_Font *font_google_sans_regular = TTF_OpenFont("./assets/GoogleSans-Regular.ttf", 64);
    TTF_Font *font_google_sans_bold = TTF_OpenFont("./assets/GoogleSans-SemiBold.ttf", 64);
    if (!font_google_sans_regular || !font_google_sans_bold) SDL_Log("%s", SDL_GetError());

    Geometry progress = create_ring_arc({256, 256}, 190, 200, -SDL_PI_F/2, 2, 64, {0.69, 0.77, 1.00, 1});
    Geometry background = create_ring({256, 256}, 190, 200, 64, {0.23, 0.25, 0.31, 1});

    Label time(renderer, font_google_sans_regular, {256, 256}, "7:14", {206, 208, 217, 255});
    time.scale = 1;
    time.update(renderer);
    time.position.x = time.position.x - time.size.x/2.0f;
    time.position.y = time.position.y - time.size.y/2.0f;

    Geometry segment = create_circle_arc({400, 400}, 64, 0, 1.8, 16, {1, 1, 1, 0.5});
    Geometry rectangle = create_rect_rounded({100, 100, 200, 200}, 32, 8, {1, 1, 1, 0.5});
    Geometry actual_rectangle = create_rect({400, 50, 50, 50}, {1, 1, 1, 0.8});

    Button button_test = Button(
        renderer, font_google_sans_bold,
        {10, 10, 110, 50}, 25.0f, 8.0f,
        "+0:30", 0.4, {234, 236, 252, 255},
        {0.22, 0.24, 0.31, 1}, {0.26, 0.29, 0.36, 1}, {0.33, 0.36, 0.43, 1}
    );

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            button_test.update(renderer, event);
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

        segment.render(renderer);
        rectangle.render(renderer);
        actual_rectangle.render(renderer);

        if (button_test.active)
            SDL_Log("Button was pushed\n");

        button_test.render(renderer);

        SDL_RenderPresent(renderer);
    }

    TTF_CloseFont(font_google_sans_bold);
    TTF_CloseFont(font_google_sans_regular);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    SDL_Quit();

    return 0;
}
