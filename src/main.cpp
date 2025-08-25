#include "Character.h"
#include "Prop.h"
#include "raylib.h"
#include "raymath.h"

int main()

{
    const int windowDimensions[2]{ 318, 318 };
    InitWindow(windowDimensions[0], windowDimensions[1], "Gabe's Top Down RPG Game");
    SetTargetFPS(60);
    Texture2D mapTexture = LoadTexture("nature_tileset/OpenWorldMap24x24.png");
    Vector2   mapPos{ 0.0, 0.0 };
    float     mapScale{ 4.0 };
    Character knight{ windowDimensions[0], windowDimensions[1] };

    Prop rock{
        Vector2{ 0.f, 0.f },
        LoadTexture("nature_tileset/Rock.png")
    };

    while (!WindowShouldClose())
    {
        BeginDrawing();
        ClearBackground(WHITE);
        mapPos = Vector2Scale(knight.getWorldPos(), -1.f);
        DrawTextureEx(mapTexture, mapPos, 0.0, mapScale, WHITE);
        rock.Render(knight.getWorldPos());
        knight.tick(GetFrameTime());
        if (knight.getWorldPos().x < 0.f || knight.getWorldPos().y < 0.f
            || knight.getWorldPos().x + windowDimensions[0] > mapTexture.width * mapScale
            || knight.getWorldPos().y + windowDimensions[1] > mapTexture.height * mapScale)
        {
            knight.undoMovement();
        }
        EndDrawing();
    }

    // UnloadTexture(knight.idle);
    UnloadTexture(mapTexture);
    CloseWindow();
}
