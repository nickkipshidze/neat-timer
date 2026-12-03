#pragma once

#include <vector>
#include <SDL3/SDL.h>

struct Geometry {
    std::vector<SDL_Vertex> vertices;
    std::vector<int> indices;

    void render(SDL_Renderer *renderer);
    void merge(Geometry &other);
    void recolor(SDL_FColor color);
    void translate(SDL_FPoint delta);
};

Geometry create_circle(SDL_FPoint position, float radius, int segments, SDL_FColor color);

Geometry create_circle_arc(SDL_FPoint position, float radius, float deg_start, float deg_end, int segments, SDL_FColor color);

Geometry create_ring(SDL_FPoint position, float radius_inner, float radius_outer, int segments, SDL_FColor color);

Geometry create_ring_arc(SDL_FPoint position, float radius_inner, float radius_outer, float deg_start, float deg_end, int segments, SDL_FColor color);

Geometry create_rect(SDL_FRect rect, SDL_FColor color);

Geometry create_rect_rounded(SDL_FRect rect, float radius, int segments, SDL_FColor color);
