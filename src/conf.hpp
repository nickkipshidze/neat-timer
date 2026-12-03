#pragma once

#include <SDL3/SDL.h>

namespace conf {
    inline const char title[] = "Neat Timer";
    inline SDL_Point window_size = {512, 512};
    inline SDL_Point logical_size = {512, 512};
    inline bool vsync = true;
};
