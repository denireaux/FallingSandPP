#include "Particle.h"
#include "Grid.h"

void Particle::tryNormalMovement(Grid& grid) {
    if (grid.isEmpty(x, y - 1)) {
        grid.move(x, y, x, y - 1);
        return;
    }
    tryDiagonalMovement(grid);
}

void Particle::tryLiquidMovement(Grid& grid) {
    if (grid.isEmpty(x, y - 1)) { grid.move(x, y, x, y - 1); return; }

    int dir = GetRandomValue(0, 1) ? -1 : 1;
    if (grid.isEmpty(x + dir, y - 1)) { grid.move(x, y, x + dir, y - 1); return; }
    if (grid.isEmpty(x - dir, y - 1)) { grid.move(x, y, x - dir, y - 1); return; }
    if (grid.isEmpty(x + dir, y))     { grid.move(x, y, x + dir, y);     return; }
    if (grid.isEmpty(x - dir, y))     { grid.move(x, y, x - dir, y); }
}

bool Particle::touches(const Grid& grid, ParticleType t) const {
    static constexpr int offsets[4][2] = {{-1, 0}, {1, 0}, {0, 1}, {0, -1}};
    for (auto& o : offsets) {
        Particle* p = grid.get(x + o[0], y + o[1]);
        if (p && p->getType() == t) return true;
    }
    return false;
}

void Particle::tryDiagonalMovement(Grid& grid) {
    int dir = GetRandomValue(0, 1) ? -1 : 1;
    if (grid.isEmpty(x + dir, y - 1))      grid.move(x, y, x + dir, y - 1);
    else if (grid.isEmpty(x - dir, y - 1)) grid.move(x, y, x - dir, y - 1);
}
