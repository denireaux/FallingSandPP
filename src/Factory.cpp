#include "Particle.h"
#include "SandParticle.h"
#include "WaterParticle.h"
#include "WetSandParticle.h"

std::unique_ptr<Particle> createParticle(ParticleType type, int x, int y) {
    switch (type) {
        case ParticleType::Sand: return std::make_unique<SandParticle>(x, y);
        case ParticleType::Water: return std::make_unique<WaterParticle>(x, y);
        case ParticleType::WetSand: return std::make_unique<WetSandParticle>(x, y);
        default:                 return nullptr;
    }
}
