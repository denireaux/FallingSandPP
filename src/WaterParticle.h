#pragma once
#include "Grid.h"
#include "Particle.h"

class WaterParticle : public Particle {
public:
    WaterParticle(int x, int y) : Particle(x, y, ParticleType::Water) {}

    Color color() const override { return {0, 120, 255, 255}; }

    void update(float gravity, Grid& grid) override {
        velocity += gravity * 15.f;
        if (velocity > 1.5f) velocity = 1.5f;
        int steps = static_cast<int>(velocity);
        velocity -= steps;

        for (int i = 0; i < steps; i++) tryLiquidMovement(grid);
    }
};
