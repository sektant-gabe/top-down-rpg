#include "raylib.h"

class Character
{
public:
    Character(int windowWidth, int windowHeight);

    Vector2 getWorldPos() { return worldPos; };

    void tick(float deltaTime);
    void undoMovement();

private:
    Texture2D   idle    = LoadTexture("characters/knight_idle_spritesheet.png");
    Texture2D   run     = LoadTexture("characters/knight_run_spritesheet.png");
    Texture2D   texture = LoadTexture("characters/knight_idle_spritesheet.png");
    Vector2     screenPos{};
    Vector2     worldPos{};
    Vector2     worldLastPosFrame{};
    float       rightLeft{ 1.f };
    float       runningTime{};
    int         frame{};
    const int   maxFrames{ 6 };
    const float speed{ 4.f };
    const float updateTime{ 1.f / 12.f };
    float       width{};
    float       height{};
    float       scale{ 4.0f };
};
