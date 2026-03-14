#include <raylib.h>
#include <iostream>
#include "button.hpp"

//EVERYTHING HERE IS DONE AND CODED BY Aurelius(杜有福) including graphics, on the span of 13-14 March
int main()
{
    // FLAG_WINDOW_RESIZABLE allows fullscreen toggling with F11, it also lets ToggleFullscreen() work correctly
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(640, 480, "Liminal Psychosis");

    SetTargetFPS(60);

    /// Gap between buttons: 48px button height + 8px spacing = 56px
    float gap = 56.0f;

    Texture2D background = LoadTexture("Graphics/brain2.png");

    // Render canvas, the game draws to 640x480 texture.
    // The canvas is then scaled up to fill the real screen.
    // This keeps pixel art sharp at any window size.
    RenderTexture2D canvas = LoadRenderTexture(640, 480);
    SetTextureFilter(canvas.texture, TEXTURE_FILTER_POINT);

    // Buttons start at {0,0} and scaled multiplier of 1, its also set every frame in the loop
    Button startButton{"Graphics/btn_start.png", {0, 0}, 1};
    Button exitButton{"Graphics/btn_exit.png", {0, 0}, 1};
    Button menuButton{"Graphics/btn_menu.png", {0, 0}, 1};
    bool exit = false;

    while(WindowShouldClose() == false && exit == false){

        // Recalculate button position every frame so they stay in the
        // bottom-right corner when the window is resized or goes fullscreen
        float btnX = GetScreenWidth()  - 345 + 12.0f;       // right-aligned with padding
        float btnY = GetScreenHeight() - 180 + 10.0f;       // bottom-aligned with padding
        startButton.SetPosition({btnX, btnY});
        menuButton.SetPosition ({btnX, btnY + gap});
        exitButton.SetPosition ({btnX, btnY + gap*2});

        // Scale mouse position from real screen down to canvas coordinates.
        // Without this, clicks would miss the buttons at fullscreen.
        Vector2 mousePosition = GetMousePosition();
        mousePosition.x = mousePosition.x * (640.0f / GetScreenWidth());
        mousePosition.y = mousePosition.y * (480.0f / GetScreenHeight());

        bool mousePressed = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        // TODO: replace console output with scene switch when ready
        if(startButton.isPressed(mousePosition, mousePressed)){
            std::cout << "Start Button Pressed" << std::endl;
        }

        // Setting exit = true ends the loop cleanly on the next frame
        if(exitButton.isPressed(mousePosition, mousePressed)){
            exit = true;
        }

        // TODO: replace with menu scene switch
        if(menuButton.isPressed(mousePosition, mousePressed)){
            std::cout << "Menu pressed" << std::endl;
        }

        // F11 toggles between windowed and fullscreen
        if(IsKeyPressed(KEY_F11)){
            ToggleFullscreen();
        }
       
        // Draw everything to the 640x480 canvas first
        BeginTextureMode(canvas);
            ClearBackground(BLACK);
            DrawTexture(background, 0, 0, WHITE);
            startButton.Draw();
            menuButton.Draw();
            exitButton.Draw();
        EndTextureMode();

        // Scale the canvas up to fill the real screen.
        // Negative height (-480) flips the texture based on Raylib's RenderTexture
        // is stored upside down internally so this corrects it.
        BeginDrawing();
            ClearBackground(BLACK);
            DrawTexturePro(
                canvas.texture,
                {0, 0, 640, -480},
                {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()},
                {0, 0}, 0.0f, WHITE
    );
EndDrawing();
    }

    UnloadRenderTexture(canvas);
    CloseWindow();
}
