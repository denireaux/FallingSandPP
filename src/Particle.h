#pragma once
#include <cstdint>
#include <memory>
#include "raylib.h"

enum class ParticleType { Sand, Water, WetSand, Lava, Steam };

class Grid;

class Particle {
public:
    int x, y;
    float velocity = 0.f;
    bool willSink = false;
    bool isStatic = false;
    bool ishot = false;
    uint32_t lastFrame = 0;

    Particle(int x, int y, ParticleType type) : x(x), y(y), type(type) {}
    
    virtual ~Particle() = default;
    virtual void update(float gravity, Grid& grid) = 0;
    virtual Color color() const = 0;

    ParticleType getType() const { return type; }

protected:
    void tryLiquidMovement(Grid& grid);
    ParticleType type;

    void tryNormalMovement(Grid& grid);
    bool touches(const Grid& grid, ParticleType t) const;

    void tryDiagonalMovement(Grid& grid);
    bool tryWetSelf(Grid& grid);
};

std::unique_ptr<Particle> createParticle(ParticleType type, int x, int y);
