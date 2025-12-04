#include "raylib.h"

int main() {
    InitWindow(1280, 720, "raylib test");
    while(!WindowShouldClose()) {
        BeginDrawing();
            ClearBackground(RAYWHITE);
            DrawText("Hello World", 450, 150, 20, BLACK);
        EndDrawing();
            
    }
    CloseWindow();
}