#include "Character.h"

#include "raylib.h"
#include "raymath.h"

Character::Character(int windowWidth, int windowHeight)
{
    width  = texture.width / (float)maxFrames;
    height = texture.height;

    screenPos = { static_cast<float>(windowWidth) / 2.0f - scale * (0.5f * width),
                  static_cast<float>(windowHeight) / 2.0f - scale * (0.5f * height) };
}

void Character::undoMovement()
{
    worldPos = worldLastPosFrame;
}

void Character::tick(float deltaTime)
{
    worldLastPosFrame = worldPos;
    Vector2 direction{};
    if (IsKeyDown(KEY_A)) { direction.x -= 1.0; }
    if (IsKeyDown(KEY_D)) { direction.x += 1.0; }
    if (IsKeyDown(KEY_W)) { direction.y -= 1.0; }
    if (IsKeyDown(KEY_S)) { direction.y += 1.0; }

    if (Vector2Length(direction) != 0.0)
    {
        worldPos = Vector2Add(worldPos, Vector2Scale(Vector2Normalize(direction), speed));
        direction.x < 0.f ? rightLeft = -1.f : rightLeft = 1.f;
        texture = run;
    }
    else { texture = idle; }

    runningTime += deltaTime;
    if (runningTime >= updateTime)
    {
        runningTime = 0.0f;
        frame++;
        if (frame > maxFrames) { frame = 0; }
    }

    Rectangle sourceRec{ frame * width, 0.f, rightLeft * width, height };
    Rectangle destRec{ screenPos.x, screenPos.y, width * scale, height * scale };

    DrawTexturePro(texture, sourceRec, destRec, Vector2{}, 0.f, WHITE);
}
