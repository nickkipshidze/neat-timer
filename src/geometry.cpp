#include <vector>
#include <SDL3/SDL.h>

#include "geometry.hpp"

void Geometry::render(SDL_Renderer *renderer) {
    SDL_RenderGeometry(renderer, nullptr, this->vertices.data(), this->vertices.size(), this->indices.data(), this->indices.size());
}

void Geometry::merge(Geometry &other) {
    int offset = this->vertices.size();
    for (SDL_Vertex &vertex : other.vertices)
        this->vertices.push_back(vertex);
    for (int &index : other.indices)
        this->indices.push_back(index+offset);
}

void Geometry::recolor(SDL_FColor color) {
    for (SDL_Vertex &vertex : this->vertices)
        vertex.color = color;
}

void Geometry::translate(SDL_FPoint delta) {
    for (SDL_Vertex &vertex : this->vertices) {
        vertex.position.x += delta.x;
        vertex.position.y += delta.y;
    }
}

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

Geometry create_circle_arc(SDL_FPoint position, float radius, float deg_start, float deg_end, int segments, SDL_FColor color) {
    Geometry geometry;
    geometry.vertices.push_back(SDL_Vertex{.position=position, .color=color, .tex_coord={0, 0}});
    for (int i{0}; i < segments; ++i) {
        float angle = ((deg_end - deg_start) / segments * i) + deg_start;
        geometry.vertices.push_back({.position={
            position.x + radius * SDL_cosf(angle),
            position.y + radius * SDL_sinf(angle)
        }, .color=color, .tex_coord={0, 0}});
        geometry.indices.push_back(0);
        geometry.indices.push_back(i+1);
        geometry.indices.push_back(i+2);
    }
    geometry.vertices.push_back({.position={
        position.x + radius * SDL_cosf(deg_end),
        position.y + radius * SDL_sinf(deg_end)
    }, .color=color, .tex_coord={0, 0}});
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
        float angle = ((deg_end - deg_start) / segments * i) + deg_start;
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

Geometry create_rect(SDL_FRect rect, SDL_FColor color) {
    Geometry geometry;
    geometry.vertices.push_back({.position={rect.x, rect.y}, .color=color, .tex_coord={0, 0}});
    geometry.vertices.push_back({.position={rect.x+rect.w, rect.y}, .color=color, .tex_coord={0, 0}});
    geometry.vertices.push_back({.position={rect.x, rect.y+rect.h}, .color=color, .tex_coord={0, 0}});
    geometry.vertices.push_back({.position={rect.x+rect.w, rect.y+rect.h}, .color=color, .tex_coord={0, 0}});
    geometry.indices.push_back(0);
    geometry.indices.push_back(1);
    geometry.indices.push_back(2);
    geometry.indices.push_back(1);
    geometry.indices.push_back(3);
    geometry.indices.push_back(2);
    return geometry;
}

Geometry create_rect_rounded(SDL_FRect rect, float radius, int segments, SDL_FColor color) {
    Geometry geometry;

    Geometry top_left_corner = create_circle_arc({rect.x+radius, rect.y+radius}, radius, -SDL_PI_F/2, -SDL_PI_F, segments, color);
    Geometry top_right_corner = create_circle_arc({rect.x+rect.w-radius, rect.y+radius}, radius, -SDL_PI_F/2, 0, segments, color);
    Geometry bottom_left_corner = create_circle_arc({rect.x+rect.w-radius, rect.y+rect.h-radius}, radius, 0, SDL_PI_F/2, segments, color);
    Geometry bottom_right_corner = create_circle_arc({rect.x+radius, rect.y+rect.h-radius}, radius, SDL_PI_F/2, SDL_PI_F, segments, color);

    geometry.merge(top_left_corner);
    geometry.merge(top_right_corner);
    geometry.merge(bottom_left_corner);
    geometry.merge(bottom_right_corner);

    // Fill in the big rectangle
    geometry.indices.push_back(1);
    geometry.indices.push_back((segments+2)*3+1);
    geometry.indices.push_back((segments+2)*2+segments+1);
    geometry.indices.push_back(1);
    geometry.indices.push_back((segments+2)+1);
    geometry.indices.push_back((segments+2)*2+segments+1);

    // Left bar
    geometry.indices.push_back(segments+1);
    geometry.indices.push_back((segments+2)*3);
    geometry.indices.push_back((segments+2)*3+segments+1);
    geometry.indices.push_back(0);
    geometry.indices.push_back(segments+1);
    geometry.indices.push_back((segments+2)*3);

    // Right bar
    geometry.indices.push_back(segments+2);
    geometry.indices.push_back((segments+2)*2);
    geometry.indices.push_back((segments+2)*2+1);
    geometry.indices.push_back((segments+2)+segments+1);
    geometry.indices.push_back(segments+2);
    geometry.indices.push_back((segments+2)*2+1);

    return geometry;
}
