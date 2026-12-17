#include "HomePage.h"
#include "raymath.h"
#include "raylib.h"

void HomePage::Load()
{
    titleFont = LoadFontEx("assets/fonts/retroFont/PressStart2P-Regular.ttf", 80, 0, 0);
    background = LoadTexture("assets/backgrounds/BackgroundLoading.png");
    logo = LoadTexture("assets/backgrounds/logo1.png");
}
void HomePage::Unload()
{
    UnloadFont(titleFont);
    UnloadTexture(background);
    UnloadTexture(logo);
}

static void DrawCenteredShadowText(const char *text, float y, int fontSize, Color color)
{
    int x = (GetScreenWidth() - MeasureText(text, fontSize)) / 2;
    DrawText(text, x + 3, (int)y + 3, fontSize, BLACK);
    DrawText(text, x, (int)y, fontSize, color);
}
void HomePage::Draw()
{
    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();

    // BACKGROUND: stretch to fill the window
    DrawTexturePro(background,
                   {0, 0, (float)background.width, (float)background.height},
                   {0, 0, sw, sh},
                   {0, 0}, 0.0f, WHITE);

    // Layout spacing
    int presentsSize = 25;
    float margin = 15;    // space at the very top and bottom of the screen
    float gapTop = 10;    // space between "Team10 Presents" and the logo
    float gapBottom = 10; // space between the logo and START GAME

    // LOGO: as big as possible while leaving room for the text above and below
    float maxLogoW = sw * 0.9f;
    float maxLogoH = sh - 2 * margin - presentsSize - gapTop - gapBottom - startButton.height;

    float logoScale = maxLogoW / logo.width;
    if (logo.height * logoScale > maxLogoH)
        logoScale = maxLogoH / logo.height;

    float logoW = logo.width * logoScale;
    float logoH = logo.height * logoScale;

    // Center the whole stack (text + logo + button) vertically
    float stackH = presentsSize + gapTop + logoH + gapBottom + startButton.height;
    float top = (sh - stackH) / 2;

    // "Team10 Presents" above the logo
    DrawCenteredShadowText("Team10 Presents", top, presentsSize, WHITE);

    // Logo
    float logoX = (sw - logoW) / 2;
    float logoY = top + presentsSize + gapTop;
    DrawTextureEx(logo, {logoX, logoY}, 0.0f, logoScale, WHITE);

    // START GAME below the logo
    startButton.x = (sw - startButton.width) / 2;
    startButton.y = logoY + logoH + gapBottom;

    bool isHovered = CheckCollisionPointRec(GetMousePosition(), startButton);
    hoverDuration += (isHovered ? 1.0f : -1.0f) * GetFrameTime() * 5.0f;
    hoverDuration = Clamp(hoverDuration, 0.0f, 1.0f);

    Color textColor = ColorLerp(WHITE, RED, hoverDuration);
    int startSize = 30;
    DrawCenteredShadowText("START GAME", startButton.y + (startButton.height - startSize) / 2, startSize, textColor);
}

bool HomePage::StartClicked()
{
    return (CheckCollisionPointRec(GetMousePosition(), startButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) || IsKeyPressed(KEY_ENTER);
}
