#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include "conf.hpp"

bool initialize(SDL_Window *window, SDL_Renderer *renderer) {
    if (!SDL_Init(SDL_INIT_VIDEO)) return false;

    window = SDL_CreateWindow(conf::title, conf::window_size.x, conf::window_size.y, 0);
    if (!window) return false;

    renderer = SDL_CreateRenderer(window, nullptr);
    if (!renderer) return false;

    return true;
}

int main(int, char *[]) {
    std::cout << "Hello, World!" << std::endl;

    return 0;
}
