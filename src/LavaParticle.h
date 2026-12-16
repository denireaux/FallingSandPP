#pragma ocne
#include "Grid.h"
#include "Particle.h"

class LavaParticle : public Particle {
public:
    LavaParticle(int x, int y) : Particle(x, y, ParticleType::Lava) { willSink = true; }

    Color color() const override { return { 255, 80, 0, 255 }; }

    void update(float gravity, Grid& grid) override {
        velocity += gravity * 15.f;
        if (velocity > 1.5f) velocity = 1.5f;
        int steps = static_cast<int>(velocity);
        velocity -= steps;

        for (int i = 0; i < steps; i++) {
            trySinkInWater(grid);

            if (touches(grid, ParticleType::Water)) {
                // if (auto wet = createParticle(ParticleType::WetSand, x, y)) {
                //     grid.set(x, y, std::move(wet));
                //     return;
                // }
            }
            tryNormalMovement(grid);
        }
    }

    private:
    void trySinkInWater(Grid& grid) {
        Particle* below = grid.get(x, y - 1);
        if (below && below->getType() == ParticleType::Water)
            grid.swap(x, y, x, y - 1);
    }
};