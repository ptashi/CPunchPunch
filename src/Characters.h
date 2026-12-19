#ifndef CHARACTERS_H
#define CHARACTERS_H

#include "Gameplay.h" // input_buffer_1/2 needed by Aleks.h and Thomas.h
#include "Aleks.h"
#include "Thomas.h"

// one special move: the inputs in order + its name (used by the controls page)
struct SpecialMove
{
    const char *keys[6];
    int key_count;
    const char *name;
};

static const SpecialMove ALEKS_MOVES[] = {
    {{"DOWN", "DOWN_LEFT", "LEFT", "C"}, 4, "SPINNING HOOK KICK"},
    {{"RIGHT", "DOWN_RIGHT", "DOWN", "C"}, 4, "JUMPING AXE KICK"},
};

// everything Gameplay needs to know about a fighter
struct Character
{
    const char *name;
    void (*load_sprite)(Texture2D *);
    void (*init_animations)(Player *);
    void (*animate)(Player *, bool second_player);
    Rectangle (*frame)(Animation *, int, Texture2D);
    float draw_offset_y;      // sprite is drawn this much lower (negative = higher)
    const SpecialMove *moves; // for the controls page
    int move_count;
};

// id = the card index from CharacterSelect (1 = Aleks, 3 = Thomas)
inline const Character *GetCharacter(int id)
{
    static const Character aleks = {"ALEKS", aleks_sprite, aleks_init_animations, aleks_animate,
                                    aleks_animation_frame, 0.0f, ALEKS_MOVES, 2};
    static const Character thomas = {"THOMAS", thomas_sprite, thomas_init_animations, thomas_animate,
                                     thomas_animation_frame, -20.0f, nullptr, 0};
    if (id == 3)
        return &thomas;
    return &aleks;
}

#endif