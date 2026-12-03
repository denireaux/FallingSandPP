#pragma once
#include <cstdint>
#include <memory>
#include <utility>
#include <vector>
#include "Particle.h"

// Owns every particle. y is up (like libGDX); main.cpp flips it when drawing.
class Grid {
public:
    uint32_t frame = 0;

    Grid(int w, int h) : w(w), h(h), cells(w * h) {}

    int width() const { return w; }
    int height() const { return h; }

    bool inBounds(int x, int y) const { return x >= 0 && x < w && y >= 0 && y < h; }
    bool isEmpty(int x, int y) const { return inBounds(x, y) && !cells[idx(x, y)]; }
    Particle* get(int x, int y) const { return inBounds(x, y) ? cells[idx(x, y)].get() : nullptr; }

    // Replacing a cell destroys whatever was there.
    void set(int x, int y, std::unique_ptr<Particle> p) { cells[idx(x, y)] = std::move(p); }

    void move(int x, int y, int nx, int ny) {
        auto& from = cells[idx(x, y)];
        from->x = nx;
        from->y = ny;
        cells[idx(nx, ny)] = std::move(from);
    }

    void swap(int x, int y, int nx, int ny) {
        std::swap(cells[idx(x, y)], cells[idx(nx, ny)]);
        if (auto* a = get(x, y))   { a->x = x;  a->y = y; }
        if (auto* b = get(nx, ny)) { b->x = nx; b->y = ny; }
    }

private:
    int w, h;
    std::vector<std::unique_ptr<Particle>> cells;
    int idx(int x, int y) const { return y * w + x; }
};
