#pragma once
#include "Grid.h"
#include "Particle.h"

class SteamParticle : public Particle {
public:
    SteamParticle(int x, int y) : Particle(x, y, ParticleType::Steam) {}

    Color color() const override { return {200, 213, 219, 160}; }

    void update(float gravity, Grid& grid) override {
        velocity += gravity * 5.f;
        if (velocity > 1.f) velocity = 1.f;
        int steps = static_cast<int>(velocity);
        velocity -= steps;

        for (int i = 0; i < steps; i++)
            tryRise(grid);
    }

private:
    void tryRise(Grid& grid) {
        if (grid.isEmpty(x, y + 1)) { grid.move(x, y, x, y + 1); return; }

        int dir = GetRandomValue(0, 1) ? -1 : 1;
        if (grid.isEmpty(x + dir, y + 1)) { grid.move(x, y, x + dir, y + 1); return; }
        if (grid.isEmpty(x - dir, y + 1)) { grid.move(x, y, x - dir, y + 1); return; }
        if (grid.isEmpty(x + dir, y))     { grid.move(x, y, x + dir, y);     return; }
        if (grid.isEmpty(x - dir, y))     { grid.move(x, y, x - dir, y); }
    }
};
