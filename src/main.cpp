#include "raylib.h"
#include "Grid.h"

constexpr int W = 1500, H = 1000;

const char* typeName(ParticleType t) {
    switch (t) {
        case ParticleType::Sand:    return "Sand";
        case ParticleType::Water:   return "Water";
        case ParticleType::WetSand: return "Wet Sand";
    }
    return "?";
}

int main() {
    InitWindow(W, H, "Falling Sand");
    SetTargetFPS(180);

    Grid grid(W, H);
    std::vector<Color> pixels(W * H, BLACK);
    Image img = GenImageColor(W, H, BLACK);
    Texture2D tex = LoadTextureFromImage(img);
    UnloadImage(img);

    ParticleType current = ParticleType::Sand;
    bool leftToRight = true;
    const int brush = 9;

    while (!WindowShouldClose()) {
        // Switch particle type
        if (IsKeyPressed(KEY_ONE)) current = ParticleType::Sand;
        if (IsKeyPressed(KEY_TWO)) current = ParticleType::Water;
        if (IsKeyPressed(KEY_THREE)) current = ParticleType::WetSand;

        float wheel = GetMouseWheelMove();
        if (wheel != 0) {
            int count = 3; // number of placeable types
            int i = static_cast<int>(current);
            i = (i + (wheel > 0 ? 1 : -1) + count) % count;
            current = static_cast<ParticleType>(i);
        }

        // Input: paint a circle of particles
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
            Vector2 m = GetMousePosition();
            int mx = (int)m.x, my = H - 1 - (int)m.y; // screen is y-down, sim is y-up
            for (int dx = -brush; dx <= brush; dx++)
                for (int dy = -brush; dy <= brush; dy++)
                    if (dx * dx + dy * dy <= brush * brush && grid.isEmpty(mx + dx, my + dy))
                        grid.set(mx + dx, my + dy, createParticle(current, mx + dx, my + dy));
        }

        // Update: bottom-up, alternating x direction each frame
        grid.frame++;
        leftToRight = !leftToRight;
        for (int y = 0; y < H; y++) {
            for (int i = 0; i < W; i++) {
                int x = leftToRight ? i : W - 1 - i;
                Particle* p = grid.get(x, y);
                if (!p || p->lastFrame == grid.frame) continue; // already moved this frame
                p->lastFrame = grid.frame;
                p->update(0.1f, grid);
            }
        }

        // Render: write grid into one texture instead of a draw call per pixel
        for (int y = 0; y < H; y++)
            for (int x = 0; x < W; x++) {
                Particle* p = grid.get(x, y);
                pixels[(H - 1 - y) * W + x] = p ? p->color() : BLACK;
            }
        UpdateTexture(tex, pixels.data());

        BeginDrawing();
        ClearBackground(BLACK);
        DrawTexture(tex, 0, 0, WHITE);
        DrawFPS(10, 10);
        DrawText(typeName(current), 10, 35, 20, WHITE);
        EndDrawing();
    }

    UnloadTexture(tex);
    CloseWindow();
}
