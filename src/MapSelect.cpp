#include "MapSelect.h"

void MapSelect::Load()
{
    titleFont = LoadFontEx("assets/fonts/retroFont/PressStart2P-Regular.ttf", 80, 0, 0);

    maps[0] = LoadTexture("assets/backgrounds/night-background.png");
    maps[1] = LoadTexture("assets/backgrounds/north-background.png");
    maps[2] = LoadTexture("assets/backgrounds/rowe-background.png");
    maps[3] = LoadTexture("assets/backgrounds/sun-background.png");
    maps[4] = LoadTexture("assets/backgrounds/union-background.png");
}

void MapSelect::Unload()
{
    UnloadFont(titleFont);
    for (int i = 0; i < MAP_COUNT; i++)
        UnloadTexture(maps[i]);
}

void MapSelect::CalculateLayout()
{
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();

    float margin = 40; // space on the left/right edges
    float gap = 20;    // space between thumbnails

    // Split the width evenly between the 5 thumbnails
    float thumbW = (sw - 2 * margin - gap * (MAP_COUNT - 1)) / MAP_COUNT;
    // Keep the same shape as the background images
    float thumbH = thumbW * maps[0].height / (float)maps[0].width;

    float y = sh * 0.5f - thumbH / 2;

    for (int i = 0; i < MAP_COUNT; i++)
    {
        thumbRects[i] = {margin + i * (thumbW + gap), y, thumbW, thumbH};
    }
}

void MapSelect::Update()
{
    CalculateLayout();

    // MOUSE: hovering highlights, clicking selects
    Vector2 mouse = GetMousePosition();
    bool mouseMoved = GetMouseDelta().x != 0 || GetMouseDelta().y != 0;

    for (int i = 0; i < MAP_COUNT; i++)
    {
        if (CheckCollisionPointRec(mouse, thumbRects[i]))
        {
            if (mouseMoved)
                highlighted = i;
            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
                selected = i;
        }
    }

    // KEYBOARD: left/right to move (wraps around), Enter to select
    if (IsKeyPressed(KEY_RIGHT))
        highlighted = (highlighted + 1) % MAP_COUNT;
    if (IsKeyPressed(KEY_LEFT))
        highlighted = (highlighted - 1 + MAP_COUNT) % MAP_COUNT;
    if (IsKeyPressed(KEY_ENTER))
        selected = highlighted;

    // Backspace goes back to the home page (ESC closes the window in raylib by default)
    if (IsKeyPressed(KEY_BACKSPACE))
        backPressed = true;

    // clicking the back button also goes back
    if (CheckCollisionPointRec(GetMousePosition(), backButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        backPressed = true;
}

// Centered text with a black drop shadow
static void DrawShadowTextCentered(Font font, const char *text, float y, float size, Color color)
{
    Vector2 textSize = MeasureTextEx(font, text, size, 2);
    Vector2 pos = {(GetScreenWidth() - textSize.x) / 2, y};
    DrawTextEx(font, text, {pos.x + 4, pos.y + 4}, size, 2, BLACK);
    DrawTextEx(font, text, pos, size, 2, color);
}

void MapSelect::Draw()
{
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();

    // BACKGROUND: big preview of the highlighted map, darkened so the UI stands out
    Texture2D preview = maps[highlighted];
    DrawTexturePro(preview,
                   {0, 0, (float)preview.width, (float)preview.height},
                   {0, 0, sw, sh},
                   {0, 0}, 0.0f, WHITE);
    DrawRectangle(0, 0, (int)sw, (int)sh, Fade(BLACK, 0.55f));

    // TITLE
    DrawShadowTextCentered(titleFont, "SELECT YOUR ARENA", sh * 0.12f, 40, ORANGE);

    // THUMBNAILS
    for (int i = 0; i < MAP_COUNT; i++)
    {
        Rectangle r = thumbRects[i];
        bool isHighlighted = (i == highlighted);

        // Make the highlighted one pop out a little
        if (isHighlighted)
        {
            float grow = 8;
            r = {r.x - grow, r.y - grow, r.width + grow * 2, r.height + grow * 2};
        }

        DrawTexturePro(maps[i],
                       {0, 0, (float)maps[i].width, (float)maps[i].height},
                       r, {0, 0}, 0.0f, WHITE);

        if (isHighlighted)
        {
            DrawRectangleLinesEx(r, 4, ORANGE);
        }
        else
        {
            DrawRectangleRec(r, Fade(BLACK, 0.4f)); // dim the others
            DrawRectangleLinesEx(r, 2, WHITE);
        }

        // Map name under the thumbnail
        int nameSize = 20;
        int nameX = (int)(r.x + (r.width - MeasureText(mapNames[i], nameSize)) / 2);
        int nameY = (int)(r.y + r.height + 12);
        DrawText(mapNames[i], nameX + 2, nameY + 2, nameSize, BLACK);
        DrawText(mapNames[i], nameX, nameY, nameSize, isHighlighted ? ORANGE : WHITE);
    }

    // CONTROLS HINT at the bottom
    const char *hint = "LEFT / RIGHT to choose   -   ENTER or CLICK to fight   -   BACKSPACE to go back";
    int hintSize = 18;
    DrawText(hint, (int)(sw - MeasureText(hint, hintSize)) / 2, (int)(sh - 50), hintSize, LIGHTGRAY);

    // back button, turns red when hovered
    Color backColor = CheckCollisionPointRec(GetMousePosition(), backButton) ? RED : WHITE;
    DrawText("< BACK", (int)backButton.x + 10, (int)backButton.y + 8, 25, backColor);
}
