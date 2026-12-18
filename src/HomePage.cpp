#include "HomePage.h"
#include "raymath.h"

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

// block button, dark box that turns red when hovered or picked
static void DrawHoverButton(const char *text, Rectangle button, bool selected)
{
    bool hovered = CheckCollisionPointRec(GetMousePosition(), button);

    DrawRectangleRounded(button, 0.3f, 8, (hovered || selected) ? RED : Fade(BLACK, 0.65f)); // the block

    int size = 30;
    int x = (int)(button.x + (button.width - MeasureText(text, size)) / 2);
    int y = (int)(button.y + (button.height - size) / 2);
    DrawText(text, x + 3, y + 3, size, BLACK);
    DrawText(text, x, y, size, WHITE);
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
    float maxLogoH = sh - 2 * margin - presentsSize - gapTop - gapBottom * 2 - startButton.height * 2; // CHANGED: room for 2 rows of buttons

    float logoScale = maxLogoW / logo.width;
    if (logo.height * logoScale > maxLogoH)
        logoScale = maxLogoH / logo.height;

    float logoW = logo.width * logoScale;
    float logoH = logo.height * logoScale;

    // Center the whole stack (text + logo + button) vertically
    float stackH = presentsSize + gapTop + logoH + gapBottom * 2 + startButton.height * 2; // CHANGED: 2 rows of buttons
    float top = (sh - stackH) / 2;

    // Logo, drawn bigger than its spot so it fills more of the screen (the png has empty space around it)
    float logoBoost = 1.3f; // make the logo bigger/smaller here
    float logoY = top + presentsSize + gapTop;
    float bigW = logoW * logoBoost;
    float bigH = logoH * logoBoost;
    DrawTextureEx(logo, {(sw - bigW) / 2, logoY + (logoH - bigH) / 2}, 0.0f, logoScale * logoBoost, WHITE);

    // "Team10 Presents" above the logo (drawn after the logo so it stays on top)
    DrawCenteredShadowText("Team10 Presents", top, presentsSize, WHITE);

    // MODE BUTTONS side by side under the logo
    pvpButton.x = sw / 2 - pvpButton.width - 20;
    bossButton.x = sw / 2 + 20;
    pvpButton.y = logoY + logoH + gapBottom;
    bossButton.y = pvpButton.y;
    // clicking a mode button picks it, it stays red until the other one is clicked
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (CheckCollisionPointRec(GetMousePosition(), pvpButton))
            selectedMode = 1;
        if (CheckCollisionPointRec(GetMousePosition(), bossButton))
            selectedMode = 2;
    }
    DrawHoverButton("1 PLAYER", bossButton, selectedMode == 2);
    DrawHoverButton("2 PLAYER", pvpButton, selectedMode == 1);

    // START GAME below the mode buttons
    startButton.x = (sw - startButton.width) / 2;
    startButton.y = pvpButton.y + pvpButton.height + gapBottom; // CHANGED: was under the logo

    bool isHovered = CheckCollisionPointRec(GetMousePosition(), startButton);
    hoverDuration += (isHovered ? 1.0f : -1.0f) * GetFrameTime() * 5.0f;
    hoverDuration = Clamp(hoverDuration, 0.0f, 1.0f);

    Color textColor = ColorLerp(WHITE, RED, hoverDuration);
    int startSize = 30;
    DrawCenteredShadowText("START GAME", startButton.y + (startButton.height - startSize) / 2, startSize, textColor);
}

bool HomePage::StartClicked()
{
    return CheckCollisionPointRec(GetMousePosition(), startButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool HomePage::PvpClicked()
{
    return CheckCollisionPointRec(GetMousePosition(), pvpButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

bool HomePage::BossClicked()
{
    return CheckCollisionPointRec(GetMousePosition(), bossButton) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
