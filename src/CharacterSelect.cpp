#include "CharacterSelect.h"

void CharacterSelect::Load()
{
    titleFont = LoadFontEx("assets/fonts/retroFont/PressStart2P-Regular.ttf", 80, 0, 0);

    icons[0] = LoadTexture("assets/icons/johnicon.png");
    icons[1] = LoadTexture("assets/icons/olaicon.png");
    icons[2] = LoadTexture("assets/icons/pemaicon.png");
    icons[3] = LoadTexture("assets/icons/thomasicon.png");

    CalculateLayout();
}

void CharacterSelect::Unload()
{
    UnloadFont(titleFont);
    for (int i = 0; i < CHAR_COUNT; i++)
        UnloadTexture(icons[i]);
}

void CharacterSelect::Reset()
{
    locked[0] = false;
    locked[1] = false;
    backPressed = false;
}

void CharacterSelect::CalculateLayout()
{
    float gap = 40;
    float size = (GetScreenWidth() - 200 - gap * (CHAR_COUNT - 1)) / CHAR_COUNT;
    float y = GetScreenHeight() * 0.5f - size / 2;

    for (int i = 0; i < CHAR_COUNT; i++)
        cards[i] = {100 + i * (size + gap), y, size, size};
}

// Moves a player's cursor, skipping fighters that aren't ready
void CharacterSelect::Move(int player, int direction)
{
    do
    {
        cursor[player] = (cursor[player] + direction + CHAR_COUNT) % CHAR_COUNT;
    } while (!available[cursor[player]]);
}

void CharacterSelect::Update()
{
    const int leftKey[2] = {KEY_A, KEY_LEFT};
    const int rightKey[2] = {KEY_D, KEY_RIGHT};
    const int selectKey[2] = {KEY_SPACE, KEY_ENTER};

    for (int p = 0; p < 2; p++)
    {
        if (!locked[p])
        {
            if (IsKeyPressed(leftKey[p])) Move(p, -1);
            if (IsKeyPressed(rightKey[p])) Move(p, 1);
        }
        if (IsKeyPressed(selectKey[p]))
            locked[p] = true;
    }

    // Mouse: the first click picks for P1, the next for P2
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        for (int i = 0; i < CHAR_COUNT; i++)
        {
            if (available[i] && CheckCollisionPointRec(GetMousePosition(), cards[i]))
            {
                int p = locked[0] ? 1 : 0;
                cursor[p] = i;
                locked[p] = true;
            }
        }
    }

    // Backspace undoes the picks first, then goes back
    if (IsKeyPressed(KEY_BACKSPACE))
    {
        if (locked[0] || locked[1])
            Reset();
        else
            backPressed = true;
    }
}

void CharacterSelect::Draw()
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();
    const Color playerColor[2] = {SKYBLUE, RED};

    DrawRectangle(0, 0, sw, sh, {20, 20, 35, 255});

    const char *title = "CHOOSE YOUR FIGHTER";
    Vector2 titleSize = MeasureTextEx(titleFont, title, 40, 2);
    DrawTextEx(titleFont, title, {(sw - titleSize.x) / 2, sh * 0.12f}, 40, 2, ORANGE);

    for (int i = 0; i < CHAR_COUNT; i++)
    {
        Rectangle r = cards[i];
        DrawTexturePro(icons[i], {0, 0, (float)icons[i].width, (float)icons[i].height},
                       r, {0, 0}, 0.0f, available[i] ? WHITE : DARKGRAY);
        DrawRectangleLinesEx(r, 2, WHITE);
        DrawText(names[i], (int)(r.x + (r.width - MeasureText(names[i], 24)) / 2),
                 (int)(r.y + r.height + 20), 24, WHITE);

        if (!available[i])
            DrawText("COMING SOON", (int)(r.x + (r.width - MeasureText("COMING SOON", 20)) / 2),
                     (int)(r.y + r.height / 2), 20, WHITE);
    }

    // Player borders (P2 sits inside P1, so both show on the same card)
    for (int p = 0; p < 2; p++)
    {
        Rectangle r = cards[cursor[p]];
        float grow = (p == 0) ? 10.0f : 4.0f;
        DrawRectangleLinesEx({r.x - grow, r.y - grow, r.width + grow * 2, r.height + grow * 2},
                             5, playerColor[p]);

        const char *label = TextFormat("P%d %s", p + 1, locked[p] ? "READY!" : "");
        DrawText(label, (int)r.x, (int)(r.y - 45 - p * 30), 24, playerColor[p]);
    }

    const char *hint = "P1: A / D + SPACE    P2: ARROWS + ENTER    BACKSPACE: undo / back";
    DrawText(hint, (sw - MeasureText(hint, 18)) / 2, sh - 50, 18, LIGHTGRAY);
}
