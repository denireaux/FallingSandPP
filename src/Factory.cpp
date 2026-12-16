#include "Particle.h"
#include "SandParticle.h"
#include "WaterParticle.h"
#include "WetSandParticle.h"
#include "LavaParticle.h"
#include "SteamParticle.h"

std::unique_ptr<Particle> createParticle(ParticleType type, int x, int y) {
    switch (type) {
        case ParticleType::Sand: return std::make_unique<SandParticle>(x, y);
        case ParticleType::Water: return std::make_unique<WaterParticle>(x, y);
        case ParticleType::WetSand: return std::make_unique<WetSandParticle>(x, y);
        case ParticleType::Lava: return std::make_unique<LavaParticle>(x, y);
        case ParticleType::Steam: return std::make_unique<SteamParticle>(x, y);

        default:                 return nullptr;
    }
}
