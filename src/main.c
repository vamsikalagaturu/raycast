#include "raylib.h"
#include "raymath.h"
#include <stdio.h>

#define SCREEN_WIDTH 1000
#define SCREEN_HEIGHT 800

#define BG_COLOR 0x1a1a1aFF

#define PLAYER_SIZE 10
#define FOV_LENGTH 300


// player
typedef struct Player {
    Vector2 position;
    float rotation;
    float fov;

    float moveSpeed;
    float rotSpeed;

    Color color;
} Player;


int main(void)
{
    // init player
    Player player    = {0};
    player.position  = (Vector2){500, 400};
    player.rotation  = 0.0f;
    player.moveSpeed = 2.0f;
    player.rotSpeed  = 1.0f;
    player.fov       = 60.0f;
    player.color     = BLUE;

    SetConfigFlags(FLAG_MSAA_4X_HINT);
    // init window
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "raycast");
    
    // get reefresh rate of monitor
    int refreshRate = GetMonitorRefreshRate(GetCurrentMonitor());
    printf("Refresh rate: %d\n", refreshRate);

    SetTargetFPS(refreshRate);

    while (!WindowShouldClose())
    {
        BeginDrawing();
        {
            ClearBackground(GetColor(BG_COLOR));
                
            // draw player
            DrawCircleV(player.position, PLAYER_SIZE, player.color);

            // handle input
            if (IsKeyDown(KEY_W)) {
                Vector2 forward = (Vector2){cosf(DEG2RAD*player.rotation), sinf(DEG2RAD*player.rotation)};
                player.position = Vector2Add(player.position, Vector2Scale(forward, player.moveSpeed));
            }
            if (IsKeyDown(KEY_S)) {
                Vector2 backward = (Vector2){-cosf(DEG2RAD*player.rotation), -sinf(DEG2RAD*player.rotation)};
                player.position = Vector2Add(player.position, Vector2Scale(backward, player.moveSpeed));
            }
            if (IsKeyDown(KEY_A)) {
                player.rotation -= player.rotSpeed;
            }
            if (IsKeyDown(KEY_D)) {
                player.rotation += player.rotSpeed;
            }
        }
        EndDrawing();
    }

    CloseWindow();

    return 0;
}
