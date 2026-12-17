#include "Gameplay.h"
#include "Animation.h"
#include "raylib.h"
#include "Aleks.h"
#include "Thomas.h"
#include "Collisions.h"

#include "RoundHud.h"
#include <algorithm>
#include <cmath>

namespace {
bool Clicked(Rectangle button)
{
    return CheckCollisionPointRec(GetMousePosition(), button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}

void DrawButton(Rectangle button, const char *label)
{
    bool hover = CheckCollisionPointRec(GetMousePosition(), button);
    DrawRectangleRec(button, hover ? GOLD : DARKBLUE);
    DrawRectangleLinesEx(button, 2, GOLD);
    DrawText(label, button.x + (button.width - MeasureText(label, 26))/2,
             button.y + 19, 26, hover ? BLACK : WHITE);
}

void MovePlayer(Player &player, float dt)
{
    player.anchor = player.facing_left ? -92 : 0;
    float step = std::clamp(player.pushRemaining, -600*dt, 600*dt);
    player.posX += step;
    player.pushRemaining -= step;
    Rectangle box = GetHurtbox(player);
    player.posX += std::clamp(box.x, 0.0f, GetScreenWidth() - box.width) - box.x;
}

int Strike(Player &attacker, Player &defender)
{
    Rectangle hitbox;
    if (attacker.hit || !GetHitbox(attacker, hitbox) ||
        !CheckCollisionRecs(hitbox, GetHurtbox(defender))) return 0;

    attacker.hit = true;
    const Animation &attack = attacker.animations[attacker.state];
    defender.pushRemaining = attacker.facing_left ? -attack.knockback : attack.knockback;
    return attack.damage;
}

void DrawPlayer(const Player &player, Texture2D sheet, Rectangle source)
{
    Rectangle dest = {player.posX + player.anchor, player.posY - player.jump_height,
                      source.width * 2, source.height * 2};
    if (player.facing_left) source.width *= -1;
    DrawTexturePro(sheet, source, dest, {0, 0}, 0, player.pushRemaining ? PINK : WHITE);
}
}

void Gameplay::Load()
{
    aleks_sprite(&p1_character_sheet);
    thomas_sprite(&p2_character_sheet);
    Reset();
}

void Gameplay::Reset()
{
    round = Round{};
    player1 = Player{};
    player2 = Player{};
    aleks_init_animations(&player1);
    thomas_init_animations(&player2);
    player1.posX = 250;
    player2.posX = 950;
    player2.facing_left = true;
    MovePlayer(player2, 0);
}

void Gameplay::Unload()
{
    UnloadTexture(p1_character_sheet);
    UnloadTexture(p2_character_sheet);
    // background is not unloaded here, MapSelect unloads it
}

void Gameplay::SetBackground(Texture2D new_background)
{
    background = new_background;
}

void Gameplay::Update()
{
    if (Finished()) {
        if (Clicked(replay) || IsKeyPressed(KEY_ENTER)) Reset();
        return;
    }
    float dt = GetFrameTime();
    round.Tick(dt);
    if (round.TimeExpired()) return;

    aleks_animate(&player1);
    thomas_animate(&player2);

    if (!player1.locked && player1.grounded) {
        player1.facing_left = player1.posX > player2.posX;
    }

    if (!player2.locked && player2.grounded) {
        player2.facing_left = player1.posX < player2.posX;
    }

    MovePlayer(player1, dt);
    MovePlayer(player2, dt);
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
    round.ApplyHits({Strike(player1, player2), Strike(player2, player1)});
}

void Gameplay::Draw()
{
        // draw the map first so the players show up on top of it
    Rectangle bg_source = {0, 0, (float)background.width, (float)background.height};
    Rectangle bg_dimensions = {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()};
    DrawTexturePro(background, bg_source, bg_dimensions, {0, 0}, 0.0f, WHITE);

    DrawPlayer(player1, p1_character_sheet, aleks_animation_frame(&player1.animations[player1.state], 4, p1_character_sheet));
    DrawPlayer(player2, p2_character_sheet, thomas_animation_frame(&player2.animations[player2.state], 4, p2_character_sheet));

    DrawRectangle(0, 0, GetScreenWidth(), 136, Fade(BLACK, 0.72f));
    DrawRoundHud(round);
    if (!Finished()) {
        DrawButton(back_button, "BACK");
        DrawText("P1   Arrows   S / A / D", 200, 148, 20, WHITE);
        DrawText("P2   F H   J / K / L", 975, 148, 20, WHITE);
        return;
    }

    DrawRectangle(0, 136, GetScreenWidth(), GetScreenHeight()-136, Fade(BLACK, 0.65f));
    int hp1 = round.GetFighter(0).health, hp2 = round.GetFighter(1).health;
    const char *winner = hp1 == hp2 ? "DRAW" : hp1 > hp2 ? "PLAYER 1 WINS!" : "PLAYER 2 WINS!";
    DrawText(winner, (GetScreenWidth()-MeasureText(winner, 60))/2, 166, 60, GOLD);
    DrawButton(replay, "PLAY AGAIN");
    DrawButton(home, "HOME SCREEN");
}

bool Gameplay::HomeClicked() const
{
    return Finished() && (Clicked(home) || IsKeyPressed(KEY_BACKSPACE));
}

bool Gameplay::BackClicked() const
{
    return !Finished() && Clicked(back_button);
}
