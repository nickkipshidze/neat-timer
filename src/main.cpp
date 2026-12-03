#include <format>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "conf.hpp"
#include "geometry.hpp"
#include "graphics.hpp"

class TimerApp {
    private:
        Geometry progress_arc;
        Geometry background_ring;
        
        SDL_FPoint c = {conf::logical_size.x/2.0f, conf::logical_size.y/2.0f};
        
        Geometry separator = create_rect({c.x-64, c.y, 128, 2}, {0.26, 0.27, 0.33, 1});
        
        SDL_Color ctext = {234, 236, 252, 255};
        SDL_FColor cinactive = {0.22, 0.24, 0.31, 1};
        SDL_FColor chover = {0.26, 0.29, 0.36, 1};
        SDL_FColor cactive = {0.33, 0.36, 0.43, 1};

        Label time_label;
        Button button_m30;
        Button button_00;
        Button button_p30;

        float timer_value = 60.0f;
        float timer_max = 60.0f;

    public:
        bool countdown = false;

        TimerApp(
            SDL_Renderer *renderer, TTF_Font *font_text, TTF_Font *font_buttons
        ) : time_label(renderer, font_text, {256, 256}, "00:00", {206, 208, 217, 255}),
        button_m30(renderer, font_buttons, {c.x-40-90, c.y-20+40, 80, 40}, 20.0f, 8.0f, "-0:30", 0.3, ctext, cinactive, chover, cactive),
        button_00(renderer, font_buttons, {c.x-40, c.y-20+40, 80, 40}, 20.0f, 8.0f, "0:00", 0.3, ctext, cinactive, chover, cactive),
        button_p30(renderer, font_buttons, {c.x-40+90, c.y-20+40, 80, 40}, 20.0f, 8.0f, "+0:30", 0.3, ctext, cinactive, chover, cactive)
        {
            this->progress_arc = create_ring_arc({256, 256}, 190, 200, -SDL_PI_F/2, 2, 64, {0.69, 0.77, 1.00, 1});
            this->background_ring = create_ring({256, 256}, 190, 200, 64, {0.23, 0.25, 0.31, 1});
        }

        ~TimerApp() {}

        void handle_event(SDL_Renderer *renderer, SDL_Event &event) {
            if (!this->countdown) {
                this->button_m30.update(renderer, event);
                this->button_00.update(renderer, event);
                this->button_p30.update(renderer, event);
            } else {
                // Wow this is getting really hacky.
                SDL_SetCursor(this->button_00.cursor_default);
            }
        }

        void update(SDL_Renderer *renderer, float delta_time) {
            int minutes = timer_value / 60;
            int seconds = timer_value - minutes * 60;
            this->time_label.text = std::format("{:02}:{:02}", minutes, seconds);

            if (!this->countdown) {
                if (this->button_m30.active) this->timer_max -= 30;
                if (this->button_00.active) this->timer_max = 0;
                if (this->button_p30.active) this->timer_max += 30;
                this->timer_max = SDL_clamp(this->timer_max, 0, 60*59+59);
                if (this->button_m30.active || this->button_00.active || this->button_p30.active)
                    this->timer_value = this->timer_max;
            }
            else {
                this->timer_value -= delta_time;
                this->timer_value = SDL_clamp(this->timer_value, 0, this->timer_max);
            }

            this->time_label.update(renderer);
            this->time_label.position.x = conf::logical_size.x/2.0f - this->time_label.size.x/2.0f;
            this->time_label.position.y = conf::logical_size.y/2.0f - this->time_label.size.y/2.0f;

            if (!this->countdown) this->time_label.position.y -= 40;

            this->progress_arc = create_ring_arc({256, 256}, 190, 200, -SDL_PI_F/2, -SDL_PI_F/2+(2.0f*SDL_PI_F*(1-timer_value/timer_max)), 64, {0.69, 0.77, 1.00, 1});
        }

        void render(SDL_Renderer *renderer) {
            background_ring.render(renderer);
            progress_arc.render(renderer);
            time_label.render(renderer);
            if (!this->countdown) {
                separator.render(renderer);
                button_m30.render(renderer);
                button_00.render(renderer);
                button_p30.render(renderer);
            }
        }
};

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
// Continue dev 11:36 PM (yes, same day)
// Paused dev 12:45 AM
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

    TimerApp app(renderer, font_google_sans_bold, font_google_sans_regular);

    Uint64 clock_now = SDL_GetPerformanceCounter(), clock_last = clock_now;

    bool running = true;
    while (running) {
        clock_now = SDL_GetPerformanceCounter();
        float delta_time = (float)(clock_now - clock_last) / SDL_GetPerformanceFrequency();
        clock_last = clock_now;

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            app.handle_event(renderer, event);
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    if (event.key.scancode == SDL_SCANCODE_Q)
                        running = false;
                    if (event.key.scancode == SDL_SCANCODE_SPACE)
                        app.countdown = !app.countdown;
                    break;
            }
        }

        SDL_SetRenderDrawColor(renderer, 44, 48, 61, 255);
        SDL_RenderClear(renderer);

        app.update(renderer, delta_time);
        app.render(renderer);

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
