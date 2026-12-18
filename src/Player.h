#ifndef PLAYER_H
#define PLAYER_H

#include "Animation.h"
#include "raylib.h"
#include <vector>

struct Player
{
    Animation animations[ANIM_COUNT];
    AnimState state = ANIM_IDLE;
    AnimState next = ANIM_IDLE;

    
    int health = 100;
    bool hit = false;
    float pushRemaining = 0;
    Rectangle hurtbox  = { 35, 20, 30, 130 };
    Rectangle hurt_crouch = { 40, 65, 60, 85 };
    Rectangle hurt_jump = { 35, 20, 15, 130 };

    float width = 140;
    float height;
    float velocity = 0;
    float posY = 450;
    float posX = 0;

    // offset to account for off center sprite sheet
    float anchor = 0.0;

    bool locked = false;
    bool grounded = true;
    bool crouching = false;
    bool facing_left = false;
    bool stunned = false;

    int move_state = 0;
    int hitstun = 0;

    bool special2 = false;

    Animation animations[ANIM_COUNT];
    AnimState state = ANIM_IDLE;
    AnimState next = ANIM_IDLE;

    float jump_height = 0;
    float jump_velocity = 0;
    int jump_dir = 0;

    int input_step_1 = 0;
    int input_step_2 = 0;
    float input_timer_1 = 0;
    float input_timer_2 = 0;
    float timer = 0;
};

#endif
