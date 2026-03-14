#pragma once
#include <raylib.h>

// Button represents a single clickable image button.
// It stores a GPU texture and a screen position.
// Position is set externally each frame via SetPosition()
// so buttons can adapt to window or canvas size changes.
class Button
{ 
    public:
    // Loads the image from disk, resizes it by scale,
    // and uploads it to the GPU as a Texture2D
        Button(const char* imagePath, Vector2 imagePosition, float scale);

        // Draws the button texture at its current position
        ~Button();

        // Draws the button texture at its current position
        void Draw();

        // Returns true if the mouse is inside the button bounds
        // and the mouse button was pressed this frame
        bool isPressed(Vector2 mousePos, bool mousePressed);

        // Updates the button's position — called every frame
        // so the button stays anchored correctly after resize
        void SetPosition(Vector2 newPosition) { position = newPosition; }

    private:
        Texture2D texture;  // the button image stored on the GPU
        Vector2 position;   // top-left corner of the button
};