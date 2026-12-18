#include "Gameplay.h"
#include "Animation.h"
#include "raylib.h"
#include "Aleks.h"
#include "Thomas.h"
#include "Collisions.h"
#include "Pema.h"

void Gameplay::Load()
{
    aleks_sprite(&p1_character_sheet);
    aleks_init_animations(&player1);

    thomas_sprite(&p2_character_sheet);
    thomas_init_animations(&player2);
}

void Gameplay::Reset()
{
    player1.posX = 150;
    player2.posX = 1000;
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
    aleks_animate(&player1);
    thomas_animate(&player2);

    if (!player1.locked && player1.grounded) {
        player1.facing_left = player1.posX > player2.posX;
    }

    if (!player2.locked && player2.grounded) {
        player2.facing_left = player1.posX < player2.posX;
    }

    Rectangle a = GetHurtbox(player1);
    Rectangle b = GetHurtbox(player2);

    if (player1.grounded && player2.grounded && CheckCollisionRecs(a, b)) {
        float overlap = GetCollisionRec(a, b).width;

        if (a.x < b.x) {
            player1.posX -= overlap / 2;
            player2.posX += overlap / 2;
        } else {
            player1.posX += overlap / 2;
            player2.posX -= overlap / 2;
        }
    }
}

void Gameplay::Draw()
{
        // draw the map first so the players show up on top of it
    Rectangle bg_source = {0, 0, (float)background.width, (float)background.height};
    Rectangle bg_dimensions = {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()};
    DrawTexturePro(background, bg_source, bg_dimensions, {0, 0}, 0.0f, WHITE);

    // Rectangle source = aleks_animation_frame(&player1.animations[player1.state], 4, p1_character_sheet);
    // Rectangle dimensions = {150 + player1.posX, player1.posY - player1.jump_height, source.width * 2, source.height * 2};
    // DrawTexturePro(p1_character_sheet, source, dimensions, {0, 0}, 0.0f, WHITE);
    // back button, turns red when hovered
    Color back_color = CheckCollisionPointRec(GetMousePosition(), back_button) ? RED : WHITE;
    DrawText("< BACK", back_button.x + 10, back_button.y + 8, 25, back_color);

    // draw players
    Rectangle p1_source = aleks_animation_frame(&player1.animations[player1.state], 4, p1_character_sheet);
    player1.anchor = 0.0;
    if (player1.facing_left) {
        p1_source.width = -p1_source.width;
        player1.anchor = -46 * 2;
    }
    Rectangle p1_dimensions = {player1.posX + player1.anchor, player1.posY - player1.jump_height, p1_source.width*2, p1_source.height*2};
    DrawTexturePro(p1_character_sheet, p1_source, p1_dimensions, {0, 0}, 0.0f, WHITE);

    Rectangle p2_source = thomas_animation_frame(&player2.animations[player2.state], 4, p2_character_sheet);
    player2.anchor = 0.0;
    if (player2.facing_left) {
        p2_source.width = -p2_source.width;
        player2.anchor = -46 * 2;
    }
    Rectangle p2_dimensions = {player2.posX + player2.anchor, player2.posY - 20 - player2.jump_height, p2_source.width*2, p2_source.height*2};
    DrawTexturePro(p2_character_sheet, p2_source, p2_dimensions, {0, 0}, 0.0f, WHITE);

    // draw hurt boxes (testing)
    DrawRectangleLinesEx(GetHurtbox(player1), 2, GREEN);
    DrawRectangleLinesEx(GetHurtbox(player2), 2, GREEN);

    // draw hit boxes (testing)
    Rectangle hit;
    if (GetHitbox(player1, hit)) DrawRectangleLinesEx(hit, 2, RED);
    if (GetHitbox(player2, hit)) DrawRectangleLinesEx(hit, 2, RED);

}

bool Gameplay::BackClicked()
{
    return CheckCollisionPointRec(GetMousePosition(), back_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}