================================================================
LIMINAL PSYCHOSIS - v0.5
================================================================

PROJECT OVERVIEW
----------------
Liminal Psychosis is a pixel art horror visual novel built with
C++ and Raylib. This is an early submission (v0.5) showing the
title screen and button system. The game is not finished.

What works:
- Window opens and runs at 60fps
- Title screen with background image
- Three clickable buttons: START, MENU, EXIT
- EXIT button closes the game
- F11 toggles fullscreen
- Window is resizable
- Game renders to a 640x480 canvas and scales up with
  nearest-neighbor filtering to keep pixel art sharp

What is NOT done yet:
- Scene switching (main menu -> game)
- Menu/settings screen
- Start button does not load a scene yet
- No dialogue system
- No game state management beyond exiting

Planned next:
- Add a GameState enum (TITLE, GAMEPLAY, MENU) to main.cpp
- Make START button switch state to GAMEPLAY
- Build a basic scene or dialogue screen

================================================================
HOW TO COMPILE
================================================================

Compiler: g++ (MinGW or GCC, C++17)
Required library: Raylib 5.0

Compile command (copy-paste ready):
  g++ main.cpp button.cpp -o main -lraylib

If on Windows with MinGW:
  g++ main.cpp button.cpp -o main.exe -lraylib -lopengl32 -lgdi32 -lwinmm

Place all images inside a folder called Graphics/
Required files:
  Graphics/brain2.png
  Graphics/btn_start.png
  Graphics/btn_menu.png
  Graphics/btn_exit.png

================================================================
HOW TO RUN
================================================================

Run the compiled executable:
  ./main        (Linux/Mac)
  main.exe      (Windows)

Controls:
  Mouse left click  - press buttons
  F11               - toggle fullscreen
  Close button      - exit window

Known issues:
  - START and MENU buttons print to console but do not change scenes
  - No settings screen exists yet
  - Buttons are image-based, so no hover state yet

================================================================
PROJECT STRUCTURE
================================================================

liminal-psychosis/
  main.cpp       - Entry point. Initializes window, runs the
                   main game loop, handles input, draws all
                   objects to the render canvas each frame.
                   This is where scene switching will live.

  button.hpp     - Defines the Button class. Stores a Texture2D
                   and a Vector2 position. Declares Draw(),
                   isPressed(), and SetPosition().

  button.cpp     - Implements the Button class. The constructor
                   loads an image, resizes it by scale, converts
                   it to a GPU texture, then frees the CPU image.
                   isPressed() uses CheckCollisionPointRec to
                   check if the mouse is inside the button bounds.

  Graphics/      - Folder containing all image assets (PNG).

Main loop location:
  main.cpp — the while() loop starting at line ~30

State transitions:
  Not yet implemented. Currently only EXIT changes state (bool exit = true).
  Scene switching will be added using a GameState enum in main.cpp.

================================================================
CURRENT LIMITATIONS
================================================================

- No scene system — START does nothing useful yet
- No dialogue or story content loaded
- Button hover state not implemented (no visual feedback on hover)
- Mouse position is scaled to canvas coordinates but SetPosition
  still uses raw canvas values — needs cleanup
- All game logic lives in main.cpp — will need splitting as
  the project grows
- No audio

================================================================