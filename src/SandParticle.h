#pragma once
#include "Grid.h"
#include "Particle.h"

class SandParticle : public Particle {
public:
    SandParticle(int x, int y) : Particle(x, y, ParticleType::Sand) { willSink = true; }

    Color color() const override { return {255, 245, 120, 255}; }

    void update(float gravity, Grid& grid) override {
        velocity += gravity * 15.f;
        if (velocity > 1.5f) velocity = 1.5f;
        int steps = static_cast<int>(velocity);
        velocity -= steps;

        for (int i = 0; i < steps; i++) {
            trySinkInWater(grid);
            if (tryWetSelf(grid)) return;
            tryNormalMovement(grid);
        }
    }

    private:
    void trySinkInWater(Grid& grid) {
        Particle* below = grid.get(x, y - 1);
        if (below && below->getType() == ParticleType::Water)
            grid.swap(x, y, x, y - 1);
    }

    bool tryWetSelf(Grid& grid) {
        if (!touches(grid, ParticleType::Water)) return false;
        auto wet = createParticle(ParticleType::WetSand, x, y);
        if (!wet) return false;
        grid.set(x, y, std::move(wet));
        return true;
    }
};
