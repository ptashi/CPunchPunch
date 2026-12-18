#include "Gameplay.h"
#include "Animation.h"
#include "raylib.h"
#include "Aleks.h"
#include "Thomas.h"
#include "Combat.h"
#include "RoundHud.h"
#include "raymath.h"
#include "Characters.h"
#include "FightAudio.h"
// round start intro timing (seconds)
static const float INTRO_HOLD = 1.5f; // how long "ROUND START" stays fully visible
static const float INTRO_FADE = 1.0f; // how long it takes to fade out

// block button for the pause menu, turns red when hovered
static void DrawMenuButton(const char *text, Rectangle button)
{
    bool hovered = CheckCollisionPointRec(GetMousePosition(), button);
    DrawRectangleRounded(button, 0.3f, 8, hovered ? RED : Fade(BLACK, 0.65f));
    int size = 30;
    DrawText(text, (int)(button.x + (button.width - MeasureText(text, size)) / 2), (int)(button.y + (button.height - size) / 2), size, WHITE);
}

// draws "P1" / "P2" centered above a player's hurtbox (their head)
static void DrawPlayerTag(const char *tag, Rectangle hurtbox, Color color)
{
    int size = 25;
    int x = (int)(hurtbox.x + (hurtbox.width - MeasureText(tag, size)) / 2);
    int y = (int)(hurtbox.y - 35); // 35 pixels above the head
    DrawText(tag, x + 2, y + 2, size, BLACK);
    DrawText(tag, x, y, size, color);
}

// ---------- CONTROLS PAGE ----------

static const int KEY_SIZE = 34; // size of one keyboard key icon

// one special move: the inputs in order + its name
// arrows use names: UP, DOWN, LEFT, RIGHT, UP_LEFT, UP_RIGHT, DOWN_LEFT, DOWN_RIGHT
// struct SpecialMove
// {
//     const char *keys[6];
//     int key_count;
//     const char *name;
// };

// Aleks' special moves (add more rows here as they get made)
// static const SpecialMove ALEKS_MOVES[] = {
//     {{"DOWN", "DOWN_LEFT", "LEFT", "C"}, 4, "SPINNING HOOK KICK"},
//     {{"RIGHT", "DOWN_RIGHT", "DOWN", "C"}, 4, "JUMPING AXE KICK"},
// };
// static const int ALEKS_MOVE_COUNT = 2;

// draws one keyboard key at (x, y), arrows are drawn as triangles, returns how wide the key was
static int DrawKeyIcon(const char *key, int x, int y)
{
    // which way the triangle points (0 = right, 90 = down, 180 = left, 270 = up)
    bool is_arrow = true;
    float angle = 0;
    if (TextIsEqual(key, "RIGHT"))
        angle = 0;
    else if (TextIsEqual(key, "DOWN_RIGHT"))
        angle = 45;
    else if (TextIsEqual(key, "DOWN"))
        angle = 90;
    else if (TextIsEqual(key, "DOWN_LEFT"))
        angle = 135;
    else if (TextIsEqual(key, "LEFT"))
        angle = 180;
    else if (TextIsEqual(key, "UP_LEFT"))
        angle = 225;
    else if (TextIsEqual(key, "UP"))
        angle = 270;
    else if (TextIsEqual(key, "UP_RIGHT"))
        angle = 315;
    else
        is_arrow = false;

    int font_size = 20;
    int w = KEY_SIZE;
    if (!is_arrow && MeasureText(key, font_size) + 16 > w)
        w = MeasureText(key, font_size) + 16; // wider key for longer text

    Rectangle box = {(float)x, (float)y, (float)w, (float)KEY_SIZE};
    DrawRectangleRounded(box, 0.25f, 6, DARKGRAY);
    DrawRectangleRoundedLinesEx(box, 0.25f, 6, 2, GRAY);

    if (is_arrow)
    {
        // arrow = a line (shaft) + small triangle (head) pointing in the "angle" direction
        Vector2 center = {x + w / 2.0f, y + KEY_SIZE / 2.0f};
        Vector2 dir = Vector2Rotate({1, 0}, angle * DEG2RAD);                                                               // direction the arrow points
        DrawLineEx({center.x - dir.x * 10, center.y - dir.y * 10}, {center.x + dir.x * 4, center.y + dir.y * 4}, 3, WHITE); // shaft
        DrawPoly({center.x + dir.x * 5, center.y + dir.y * 5}, 3, 7, angle, WHITE);                                         // head
    }
    else
        DrawText(key, x + (w - MeasureText(key, font_size)) / 2, y + (KEY_SIZE - font_size) / 2, font_size, WHITE);

    return w;
}

// side panel with one player's special moves
static void DrawMovesPanel(Rectangle panel, const char *title, Color color, const SpecialMove *moves, int move_count)
{
    DrawRectangleRounded(panel, 0.05f, 8, Fade(BLACK, 0.5f));

    int x = (int)panel.x + 20;
    int y = (int)panel.y + 20;
    DrawText(title, x, y, 28, color);
    y += 40;
    DrawText("SPECIAL MOVES", x, y, 18, LIGHTGRAY);
    y += 35;

    if (move_count == 0)
    {
        DrawText("COMING SOON", x, y, 20, GRAY);
        return;
    }

    for (int m = 0; m < move_count; m++)
    {
        int key_x = x;
        for (int k = 0; k < moves[m].key_count; k++)
        {
            // put a "+" before the attack button
            if (k == moves[m].key_count - 1)
            {
                DrawText("+", key_x, y + 6, 22, WHITE);
                key_x += 20;
            }
            key_x += DrawKeyIcon(moves[m].keys[k], key_x, y) + 6;
        }
        DrawText(moves[m].name, x, y + KEY_SIZE + 8, 20, LIGHTGRAY);
        y += KEY_SIZE + 50;
    }
}

// middle panel with the general controls (2 columns)
static void DrawControlsPanel(Rectangle panel)
{
    DrawRectangleRounded(panel, 0.05f, 8, Fade(BLACK, 0.5f));
    DrawText("PLAYER 1", (int)(panel.x + (panel.width - MeasureText("PLAYER 1", 24)) / 2), (int)panel.y + 15, 24, ORANGE);

    const char *keys[8] = {"UP", "S", "DOWN", "D", "LEFT", "X", "RIGHT", "C"};
    const char *labels[8] = {"JUMP", "LIGHT PUNCH", "CROUCH", "HEAVY PUNCH", "WALK LEFT", "LIGHT KICK", "WALK RIGHT", "HEAVY KICK"};

    for (int i = 0; i < 8; i++)
    {
        int x = (int)(panel.x + 20 + (i % 2) * (panel.width / 2)); // left or right column
        int y = (int)panel.y + 55 + (i / 2) * 42;                  // row
        int w = DrawKeyIcon(keys[i], x, y);
        DrawText(labels[i], x + w + 10, y + 8, 18, WHITE);
    }
}

// ---------- GAMEPLAY ----------

void Gameplay::Load()
{
    fight_audio_reset();
}

void Gameplay::SetCharacters(int p1_id, int p2_id)
{
    if (p1_char) UnloadTexture(p1_character_sheet);
    if (p2_char) UnloadTexture(p2_character_sheet);
    p1_char = GetCharacter(p1_id);
    p2_char = GetCharacter(p2_id);
    p1_char->load_sprite(&p1_character_sheet);
    p2_char->load_sprite(&p2_character_sheet);
}

void Gameplay::Reset()
{
    fight_audio_reset();
    round = Round{};
    player1 = Player{};
    player2 = Player{};
    p1_char->init_animations(&player1);
    p2_char->init_animations(&player2);
    StartRound();
    player1.posX = 150;
    player2.posX = 1000;
    player2.facing_left = true;
}

void Gameplay::Unload()
{
    if (p1_char) UnloadTexture(p1_character_sheet);
    if (p2_char) UnloadTexture(p2_character_sheet);
    // background is not unloaded here, MapSelect unloads it
}

void Gameplay::SetBackground(Texture2D new_background)
{
    background = new_background;
}

void Gameplay::Update()
{
    // TESTING ONLY: click the BOXES button to show/hide hurtboxes and hitboxes, delete this block when done testing
    boxes_button.x = GetScreenWidth() - boxes_button.width - 20;
    if (CheckCollisionPointRec(GetMousePosition(), boxes_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        show_boxes = !show_boxes;

    fight_audio_update(GetFrameTime(), Finished(), round.GetFighter(0).health, round.GetFighter(1).health);

    if (Finished()) {
        if (IsKeyPressed(KEY_ENTER) || (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
            CheckCollisionPointRec(GetMousePosition(), replay))) Reset();
        return;
    }

    if (forfeited)
        return; // match is over, waiting for continue

    // round start intro, players cant move until it finishes
    if (intro_timer < INTRO_HOLD + INTRO_FADE)
    {
        intro_timer += GetFrameTime();
        return;
    }

    // controls page: back button, Backspace or P goes back to the pause menu
    if (show_controls)
    {
        if (IsKeyPressed(KEY_BACKSPACE) || IsKeyPressed(KEY_P) ||
            (CheckCollisionPointRec(GetMousePosition(), controls_back_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
            show_controls = false;
        return; // fight stays frozen
    }

    // pause button or P toggles pause
    if (IsKeyPressed(KEY_P) || (CheckCollisionPointRec(GetMousePosition(), pause_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
        paused = !paused;
    // resume button in the pause menu (else so it cant trigger on the same click as pause)
    else if (paused && CheckCollisionPointRec(GetMousePosition(), resume_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        paused = false;
    // controls button opens the controls page
    else if (paused && CheckCollisionPointRec(GetMousePosition(), controls_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        show_controls = true;
    // quit button in the pause menu goes to the forfeit page
    else if (paused && CheckCollisionPointRec(GetMousePosition(), quit_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        paused = false;
        forfeited = true;
    }

    if (paused || forfeited)
        return; // freeze the fight while paused

    float dt = GetFrameTime();
    round.Tick(dt);
    if (round.TimeExpired()) return;
    // aleks_animate(&player1);
    // thomas_animate(&player2, true);
    p1_char->animate(&player1, false);
    p2_char->animate(&player2, true);

    if (!player1.locked && player1.grounded)
    {
        player1.facing_left = player1.posX > player2.posX;
    }

    if (!player2.locked && player2.grounded)
    {
        player2.facing_left = player1.posX < player2.posX;
    }

    for (Player *p : {&player1, &player2}) {
        Combat::ApplyKnockback(*p, dt);
        Rectangle box = GetHurtbox(*p);
        p->posX += std::clamp(box.x, 0.0f, GetScreenWidth() - box.width) - box.x;
    }
    
    round.ApplyHits({Combat::Strike(player1, player2), Combat::Strike(player2, player1)});
    fight_audio_check_health(round.GetFighter(0).health, round.GetFighter(1).health);

    Rectangle a = GetHurtbox(player1);
    Rectangle b = GetHurtbox(player2);
    if (player1.grounded && player2.grounded && CheckCollisionRecs(a, b)) {
        Player &left = a.x < b.x ? player1 : player2;
        Player &right = a.x < b.x ? player2 : player1;
        float overlap = GetCollisionRec(a, b).width;
        float roomRight = GetScreenWidth() - std::max(a.x + a.width, b.x + b.width);
        float shift = std::min(std::min(a.x, b.x), std::max(overlap / 2, overlap - roomRight));
        left.posX -= shift;
        right.posX += overlap - shift;
    }

    // Resolve both attacks before applying damage so simultaneous KOs count.
}

void Gameplay::Draw()
{
    // draw the map first so the players show up on top of it
    Rectangle bg_source = {0, 0, (float)background.width, (float)background.height};
    Rectangle bg_dimensions = {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()};
    DrawTexturePro(background, bg_source, bg_dimensions, {0, 0}, 0.0f, WHITE);

    // pause button, turns red when hovered
    Color pause_color = CheckCollisionPointRec(GetMousePosition(), pause_button) ? RED : WHITE;
    DrawText("|| PAUSE", (int)pause_button.x + 10, (int)pause_button.y + 8, 25, pause_color);

    // draw players
    // Rectangle p1_source = aleks_animation_frame(&player1.animations[player1.state], 4, p1_character_sheet);
    // player1.anchor = 0.0;
    // if (player1.facing_left)
    // {
    //     p1_source.width = -p1_source.width;
    //     player1.anchor = -46 * 2;
    // }
    // Rectangle p1_dimensions = {player1.posX + player1.anchor, player1.posY - player1.jump_height, p1_source.width * 2, p1_source.height * 2};
    // DrawTexturePro(p1_character_sheet, p1_source, p1_dimensions, {0, 0}, 0.0f, WHITE);

    // Rectangle p2_source = thomas_animation_frame(&player2.animations[player2.state], 4, p2_character_sheet);
    // player2.anchor = 0.0;
    // if (player2.facing_left)
    // {
    //     p2_source.width = -p2_source.width;
    //     player2.anchor = -46 * 2;
    // }
    // Rectangle p2_dimensions = {player2.posX + player2.anchor, player2.posY - 20 - player2.jump_height, p2_source.width * 2, p2_source.height * 2};
    // DrawTexturePro(p2_character_sheet, p2_source, p2_dimensions, {0, 0}, 0.0f, WHITE);
        // draw players
    Rectangle p1_source = p1_char->frame(&player1.animations[player1.state], 4, p1_character_sheet);
    player1.anchor = 0.0;
    if (player1.facing_left)
    {
        p1_source.width = -p1_source.width;
        player1.anchor = -46 * 2;
    }
    Rectangle p1_dimensions = {player1.posX + player1.anchor, player1.posY + p1_char->draw_offset_y - player1.jump_height, p1_source.width * 2, p1_source.height * 2};
    DrawTexturePro(p1_character_sheet, p1_source, p1_dimensions, {0, 0}, 0.0f, WHITE);

    Rectangle p2_source = p2_char->frame(&player2.animations[player2.state], 4, p2_character_sheet);
    player2.anchor = 0.0;
    if (player2.facing_left)
    {
        p2_source.width = -p2_source.width;
        player2.anchor = -46 * 2;
    }
    Rectangle p2_dimensions = {player2.posX + player2.anchor, player2.posY + p2_char->draw_offset_y - player2.jump_height, p2_source.width * 2, p2_source.height * 2};
    DrawTexturePro(p2_character_sheet, p2_source, p2_dimensions, {0, 0}, 0.0f, WHITE);

    // P1 / P2 tags above each player's head
    DrawPlayerTag("P1", GetHurtbox(player1), SKYBLUE);
    DrawPlayerTag("P2", GetHurtbox(player2), RED);

    // TESTING ONLY: hurtboxes (green) and hitboxes (red), delete this whole block when done testing
    if (show_boxes)
    {
        DrawRectangleLinesEx(GetHurtbox(player1), 2, GREEN);
        DrawRectangleLinesEx(GetHurtbox(player2), 2, GREEN);

        Rectangle hit;
        if (GetHitbox(player1, hit))
            DrawRectangleLinesEx(hit, 2, RED);
        if (GetHitbox(player2, hit))
            DrawRectangleLinesEx(hit, 2, RED);
    }

    // TESTING ONLY: the BOXES toggle button, turns red when hovered, delete when done testing
    Color boxes_color = CheckCollisionPointRec(GetMousePosition(), boxes_button) ? RED : (show_boxes ? GREEN : LIGHTGRAY);
    DrawText(show_boxes ? "BOXES: ON" : "BOXES: OFF", (int)boxes_button.x + 10, (int)boxes_button.y + 8, 25, boxes_color);

    DrawRectangle(0, 0, GetScreenWidth(), 136, Fade(BLACK, 0.72f));
    DrawRoundHud(round);
    // round start intro: dark overlay + text, then both fade out
    if (intro_timer < INTRO_HOLD + INTRO_FADE)
    {
        int sw = GetScreenWidth();
        int sh = GetScreenHeight();

        float fade = 1.0f; // 1 = fully visible, 0 = gone
        if (intro_timer > INTRO_HOLD)
            fade = 1.0f - (intro_timer - INTRO_HOLD) / INTRO_FADE;

        DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.7f * fade));

        // text pops in (grows from 60 to 90) during the first 0.3 seconds
        const char *text = "ROUND START";
        int size = intro_timer < 0.3f ? (int)(60 + 100 * intro_timer) : 90;
        int x = (sw - MeasureText(text, size)) / 2;
        int y = (sh - size) / 2;
        DrawText(text, x + 4, y + 4, size, Fade(BLACK, fade));
        DrawText(text, x, y, size, Fade(ORANGE, fade));
    }

    // pause menu: resume, controls, quit
    if (paused && !show_controls)
    {
        float sw = (float)GetScreenWidth();
        float sh = (float)GetScreenHeight();
        DrawRectangle(0, 0, (int)sw, (int)sh, Fade(BLACK, 0.6f));
        DrawText("PAUSED", (int)(sw - MeasureText("PAUSED", 60)) / 2, (int)(sh / 3 - 30), 60, WHITE);

        resume_button.x = (sw - resume_button.width) / 2;
        resume_button.y = sh / 2 - 40;
        controls_button.x = resume_button.x;
        controls_button.y = resume_button.y + 80;
        quit_button.x = resume_button.x;
        quit_button.y = resume_button.y + 160;
        DrawMenuButton("RESUME", resume_button);
        DrawMenuButton("CONTROLS", controls_button);
        DrawMenuButton("QUIT", quit_button);
    }

    // controls page: P1 moves | general controls | P2 moves
    if (paused && show_controls)
    {
        float sw = (float)GetScreenWidth();
        float sh = (float)GetScreenHeight();
        DrawRectangle(0, 0, (int)sw, (int)sh, Fade(BLACK, 0.85f));
        DrawText("CONTROLS", (int)(sw - MeasureText("CONTROLS", 60)) / 2, 40, 60, WHITE);

        DrawMovesPanel({40, 130, 390, 520}, TextFormat("P1 - %s", p1_char->name), SKYBLUE, p1_char->moves, p1_char->move_count);
        DrawControlsPanel({(sw - 460) / 2, 130, 460, 240});
        DrawText("P2   T / F / G / H   Movement", (int)sw / 2 - 205, 405, 22, WHITE);
        DrawText("J / L   Punch      N / M   Kick", (int)sw / 2 - 205, 440, 22, WHITE);
        DrawMovesPanel({sw - 430, 130, 390, 520}, TextFormat("P2 - %s", p2_char->name), RED, p2_char->moves, p2_char->move_count);

        controls_back_button.x = (sw - controls_back_button.width) / 2;
        controls_back_button.y = sh - 120;
        DrawMenuButton("BACK", controls_back_button);
    }

    // forfeit page on top of everything
    if (forfeited || Finished())
    {
        int sw = GetScreenWidth();
        int sh = GetScreenHeight();
        DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.85f));
        int a = round.GetFighter(0).health, b = round.GetFighter(1).health;
        const char *title = forfeited ? "MATCH FORFEITED" : a == b ? "DRAW" :
                            a > b ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!";
        DrawText(title, (sw - MeasureText(title, 70)) / 2, sh / 3, 70, GOLD);
        if (Finished()) {
            replay.x = (sw - replay.width) / 2;
            replay.y = sh / 2.0f - 30;
            DrawMenuButton("PLAY AGAIN", replay);
        }

        continue_button.x = (sw - continue_button.width) / 2;
        continue_button.y = sh / 2.0f + 40;
        DrawMenuButton(Finished() ? "HOME SCREEN" : "CONTINUE", continue_button);
    }
}

bool Gameplay::HomeClicked() const
{
    return Finished() && (IsKeyPressed(KEY_BACKSPACE) ||
        (CheckCollisionPointRec(GetMousePosition(), continue_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)));
}

bool Gameplay::BackClicked()
{
    if (forfeited && CheckCollisionPointRec(GetMousePosition(), continue_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        forfeited = false; // so the next fight doesnt start on the forfeit page
        return true;
    }
    return false;
}