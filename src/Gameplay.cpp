#include "Gameplay.h"
#include "Animation.h"
#include "raylib.h"
#include "Aleks.h"

void Gameplay::Load()
{
    aleks_sprite(&p1_character_sheet);
    aleks_init_animations(&player1);
}

void Gameplay::Unload()
{
    UnloadTexture(p1_character_sheet);
    // background is not unloaded here, MapSelect unloads it
}

void Gameplay::SetBackground(Texture2D new_background)
{
    background = new_background;
}

void Gameplay::Update()
{
    aleks_animate(&player1);
}

void Gameplay::Draw()
{
    // draw the map first so the players show up on top of it
    Rectangle bg_source = {0, 0, (float)background.width, (float)background.height};
    Rectangle bg_dimensions = {0, 0, (float)GetScreenWidth(), (float)GetScreenHeight()};
    DrawTexturePro(background, bg_source, bg_dimensions, {0, 0}, 0.0f, WHITE);

    Rectangle source = animation_frame(&player1.animations[player1.state], 4, p1_character_sheet);
    Rectangle dimensions = {150 + player1.posX, player1.posY - player1.jump_height, source.width * 2, source.height * 2};
    DrawTexturePro(p1_character_sheet, source, dimensions, {0, 0}, 0.0f, WHITE);
    // back button, turns red when hovered
    Color back_color = CheckCollisionPointRec(GetMousePosition(), back_button) ? RED : WHITE;
    DrawText("< BACK", back_button.x + 10, back_button.y + 8, 25, back_color);
}

bool Gameplay::BackClicked()
{
    return CheckCollisionPointRec(GetMousePosition(), back_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
