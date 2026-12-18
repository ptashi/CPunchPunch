#ifndef THOMAS_H
#define THOMAS_H

#include "Animation.h"
#include "Player.h"
#include "raylib.h"
#include "SpecialAudio.h"
#include <vector>

inline void thomas_sprite(Texture2D *sheet) {
    Image sprite_sheet = LoadImage("assets/sprites/thomas.png");
    *sheet = LoadTextureFromImage(sprite_sheet);
    UnloadImage(sprite_sheet);
}

inline void thomas_init_animations(Player *self) {
    self->animations[ANIM_IDLE] = {
        .first = 0,
        .last = 0,
        .curr = 0,
        .dir = 1,
        .speed = 0,
        .duration_left = 0.1
    };
    self->animations[ANIM_LIGHT_PUNCH] = {
        .first = 4,
        .last = 6,
        .curr = 4,
        .dir = 1,
        .finished = false,
        .speed = 0.07,
        .duration_left = 0.1,
        .hitboxes = {{}, {}, {60, 45, 55, 10}},
        .damage = 3.5
    };
    self->animations[ANIM_HEAVY_PUNCH] = {
        .first = 8,
        .last = 11,
        .curr = 8,
        .dir = 1,
        .finished = false,
        .speed = 0.095,
        .duration_left = 0.1,
        .hitboxes = {{70, 60, 15, 35}, {60, 40, 50, 20}, {60, -10, 20, 35}},
        .damage = 7.5,
        .knockback = 42
    };
    self->animations[ANIM_LIGHT_KICK] = {
        .first = 12,
        .last = 14,
        .curr = 12,
        .dir = 1,
        .finished = false,
        .speed = 0.096,
        .duration_left = 0.1,
        .hitboxes = {{}, {75, 93, 45, 20}},
        .damage = 5
    };
    self->animations[ANIM_HEAVY_KICK] = {
        .first = 16,
        .last = 19,
        .curr = 16,
        .dir = 1,
        .finished = false,
        .speed = .095,
        .duration_left = 0.1,
        .hitboxes = {{}, {75, 87, 45, 20}, {80, 50, 45, 25}},
        .damage = 5,
        .knockback = 42
    };
    self->animations[ANIM_CROUCH] = {
        .first = 20,
        .last = 20,
        .curr = 20,
        .dir = 1,
        .stall_last = true,
        .speed = 0.04,
        .duration_left = 0.1
    };
    self->animations[ANIM_CROUCH_LK] = {
        .first = 24,
        .last = 26,
        .curr = 24,
        .dir = 1,
        .finished = false,
        .speed = 0.1,
        .duration_left = 0.1,
        .hitboxes = {{}, {90, 70, 45, 17}},
        .damage = 5
    };
    self->animations[ANIM_CROUCH_HK] = {
        .first = 28,
        .last = 31,
        .curr = 28,
        .dir = 1,
        .finished = false,
        .speed = 0.107,
        .duration_left = 0.1,
        .hitboxes = {{}, {90, 45, 45, 25}},
        .damage = 5,
        .knockback = 42
    };
    self->animations[ANIM_CROUCH_LP] = {
        .first = 32,
        .last = 34,
        .curr = 32,
        .dir = 1,
        .finished = false,
        .speed = 0.095,
        .duration_left = 0.1,
        .hitboxes = {{}, {73, 30, 30, 20}},
        .damage = 4.5
    };
    self->animations[ANIM_CROUCH_HP] = {
        .first = 36,
        .last = 39,
        .curr = 36,
        .dir = 1,
        .finished = false,
        .speed = 0.095,
        .duration_left = 0.1,
        .hitboxes = {{}, {73, 30, 30, 20}, {93, 30, 30, 20}},
        .damage = 8,
        .knockback = 42
    };
    self->animations[ANIM_JUMP] = {
        .first = 40,
        .last = 40,
        .curr = 40,
        .dir = 1,
        .finished = false,
        .speed = 0.05,
        .duration_left = 0.1
    };
    self->animations[ANIM_JUMP_LK] = {
        .first = 44,
        .last = 46,
        .curr = 44,
        .dir = 1,
        .finished = false,
        .speed = 0.09,
        .duration_left = 0.1,
        .hitboxes = {{}, {90, 80, 50, 40}},
        .damage = 8
    };
    self->animations[ANIM_JUMP_HK] = {
        .first = 48,
        .last = 51,
        .curr = 48,
        .dir = 1,
        .finished = false,
        .speed = 0.1,
        .duration_left = 0.1,
        .hitboxes = {{}, {}, {90, 85, 50, 40}},
        .damage = 10
    };
    self->animations[ANIM_SPECIAL_1] = {
        .first = 52,
        .last = 53,
        .curr = 52,
        .dir = 1,
        .finished = false,
        .stall_last = true,
        .speed = 0.085,
        .duration_left = 0.1,
        .hitboxes = {{}, {40, 75, 100, 25}},
        .damage = 10
    };
    self->animations[ANIM_SPECIAL_2] = {
        .first = 56,
        .last = 63,
        .curr = 56,
        .dir = 1,
        .finished = false,
        .super_armor = true,
        .speed = 0.07,
        .duration_left = 0.1,
        .hitboxes = {{}, {}, {10, 45, 120, 20}, {10, 45, 120, 20}, {10, 45, 120, 20}, {10, 45, 120, 20}, {10, 45, 120, 20}},
        .damage = 2.5
    };
    self->animations[ANIM_BLOCK] = {
        .first = 64,
        .last = 64,
        .curr = 64,
        .dir = 1,
        .super_armor = true,
        .stall_last = true,
        .speed = 0.0,
        .duration_left = 0.1
    };
    self->animations[ANIM_HURT] = {
        .first = 68,
        .last = 68,
        .curr = 68,
        .dir = 1,
        .finished = false,
        .stall_last = true,
        .speed = 0.0,
        .duration_left = 0.1
    };
}

inline void thomas_animate(Player *self, bool secondPlayer = false) {
    const int keyLEFT = secondPlayer ? KEY_F : KEY_LEFT;
    const int keyRIGHT = secondPlayer ? KEY_H : KEY_RIGHT;
    const int keyUP = secondPlayer ? KEY_T : KEY_UP;
    const int keyDOWN = secondPlayer ? KEY_G : KEY_DOWN;
    const int keyS = secondPlayer ? KEY_J : KEY_S;
    const int keyD = secondPlayer ? KEY_L : KEY_D;
    const int keyX = secondPlayer ? KEY_N : KEY_X;
    const int keyC = secondPlayer ? KEY_M : KEY_C;
    // If enum value of state is greather than or equal to light punch and animation is not finished, locked is set to true and player is not actionable
    // until action and animation finish.
    self->locked = self->state >= ANIM_LIGHT_PUNCH && self->state != ANIM_HURT && !self->animations[self->state].finished;
    // No input = 0, right arrow key = 1, left arrow key = -1
    self->move_state = IsKeyDown(keyRIGHT) - IsKeyDown(keyLEFT);
    // Self explanatory
    self->grounded = self->jump_height <= 0;
    self->crouching = IsKeyDown(keyDOWN) && self->grounded;
    self->stunned = self->hitstun > 0;

    if (self->stunned){
        self->hitstun--;
        bool crouch_pose = self->state == ANIM_CROUCH || (self->state >= ANIM_CROUCH_LP && self->state <= ANIM_CROUCH_HK);

        if (self->locked)
            self->animations[self->state].finished = true; // cancel the attack

        if (crouch_pose)
        {
            // crouched players stay in the crouch pose so their hurtbox doesn't change
            if (self->locked)
            {
                self->state = ANIM_CROUCH;
                animation_reset(&self->animations[ANIM_CROUCH]);
            }
        }
        else if (self->state != ANIM_HURT)
        {
            self->state = ANIM_HURT;
            animation_reset(&self->animations[ANIM_HURT]);
        }
        self->next = self->state;
    }
    else if (self->state == ANIM_HURT) // stun is over, leave the hurt pose
    {
        if (self->grounded)
            self->state = ANIM_IDLE;
        else
        {
            self->state = ANIM_JUMP;
            animation_reset(&self->animations[ANIM_JUMP]);
            self->animations[ANIM_JUMP].curr = self->animations[ANIM_JUMP].last;
        }
        self->next = self->state;
    }

    input_buffer_1(self);
    input_buffer_2(self);

        // Command check for Special 1
    if (self->input_step_1 == 0) {
        if ((!self->facing_left && IsKeyDown(keyDOWN) && !IsKeyDown(keyRIGHT)) ||
            (self->facing_left && IsKeyDown(keyDOWN) && !IsKeyDown(keyLEFT))) {
            self->input_step_1 = 1;
            self->input_timer_1 = 0.4f;
        }
    } else if (self->input_step_1 == 1) {
        if ((!self->facing_left && IsKeyDown(keyDOWN) && IsKeyDown(keyRIGHT)) ||
            (self->facing_left && IsKeyDown(keyDOWN) && IsKeyDown(keyLEFT)))  {
            self->input_step_1 = 2;
            self->input_timer_1 = 0.4f;
        }
    } else if (self->input_step_1 == 2) {
        if ((!self->facing_left && !IsKeyDown(keyDOWN) && IsKeyDown(keyRIGHT)) ||
            (self->facing_left && !IsKeyDown(keyDOWN) && IsKeyDown(keyLEFT))) {
            self->input_step_1 = 3;
            self->input_timer_1 = 0.4f;
        }
    }
    // Command check for Special 2
    if (self->input_step_2 == 0) {
        if ((!self->facing_left && IsKeyDown(keyRIGHT) && !IsKeyDown(keyDOWN)) ||
            (self->facing_left && IsKeyDown(keyLEFT) && !IsKeyDown(keyDOWN))) {
            self->input_step_2 = 1;
            self->input_timer_2 = 0.4f;
        }
    } else if (self->input_step_2 == 1) {
        if ((!self->facing_left && IsKeyDown(keyRIGHT) && IsKeyDown(keyDOWN)) ||
            (self->facing_left && IsKeyDown(keyLEFT) && IsKeyDown(keyDOWN)))  {
            self->input_step_2 = 2;
            self->input_timer_2 = 0.4f;
        }
    } else if (self->input_step_2 == 2) {
        if ((!self->facing_left && !IsKeyDown(keyRIGHT) && IsKeyDown(keyDOWN)) ||
            (self->facing_left && !IsKeyDown(keyLEFT) && IsKeyDown(keyDOWN))) {
            self->input_step_2 = 3;
            self->input_timer_2 = 0.4f;
        }
    } else if (self->input_step_2 == 2) {
        if ((!self->facing_left && IsKeyDown(keyLEFT) && IsKeyDown(keyDOWN)) ||
            (self->facing_left && IsKeyDown(keyRIGHT) && IsKeyDown(keyDOWN))) {
            self->input_step_2 = 4;
            self->input_timer_2 = 0.4f;
        }
    } else if (self->input_step_2 == 2) {
        if ((!self->facing_left && IsKeyDown(keyLEFT) && !IsKeyDown(keyDOWN)) ||
            (self->facing_left && IsKeyDown(keyRIGHT) && !IsKeyDown(keyDOWN))) {
            self->input_step_2 = 4;
            self->input_timer_2 = 0.4f;
        }
    }
    
    if (!self->locked && !self->stunned) {
        if (!self->grounded)
        {
            self->next = ANIM_JUMP;
            if (IsKeyPressed(keyX))
            {
                self->next = ANIM_JUMP_LK;
            }
            else if (IsKeyPressed(keyC))
            {
                self->next = ANIM_JUMP_HK;
            }
        }
        else if (IsKeyPressed(keyUP))
        {
            self->next = ANIM_JUMP;
        }
        else if (self->input_step_1 == 3 && IsKeyPressed(keyS))
        {
            self->next = ANIM_SPECIAL_1;
            self->input_step_1 = 0;
        }
        else if (self->input_step_2 == 3 && IsKeyPressed(keyD))
        {
            self->next = ANIM_SPECIAL_2;
            self->input_step_2 = 0;
        }
        else if (self->crouching)
        {
            self->next = ANIM_CROUCH;
            if (IsKeyPressed(keyS))
            {
                self->next = ANIM_CROUCH_LP;
            }
            else if (IsKeyPressed(keyD))
            {
                self->next = ANIM_CROUCH_HP;
            }
            else if (IsKeyPressed(keyX))
            {
                self->next = ANIM_CROUCH_LK;
            }
            else if (IsKeyPressed(keyC))
            {
                self->next = ANIM_CROUCH_HK;
            }
        } else {
            self->next = ANIM_IDLE;
            if (IsKeyPressed(keyS)) {
                self->next = ANIM_LIGHT_PUNCH;
            }
            else if (IsKeyPressed(keyD)) {
                self->next = ANIM_HEAVY_PUNCH;
            }
            else if (IsKeyPressed(keyX)) {
                self->next = ANIM_LIGHT_KICK;
            }
            else if (IsKeyPressed(keyC)) {
                self->next = ANIM_HEAVY_KICK;
            } else {
                if (self->move_state == 1) { // movement
                    if (self->posX <= 974) {
                        self->posX += 5.5;
                    }
                } else if (self->move_state == -1) {
                    if (self->posX >= -204) {
                        self->posX -= 5.5;
                    }
                }
            }
        }
        if (self->next != self->state || self->next >= ANIM_LIGHT_PUNCH) {
            self->state = self->next;
            if (self->state == ANIM_SPECIAL_1) {
                self->timer = 0.3f;
                PlaySound(thomas_special1_sfx);
            }
            if (self->state == ANIM_SPECIAL_2) {
                self->timer = 0.56f;
                PlaySound(thomas_special2_sfx); 
            }
            self->hit = false;
            animation_reset(&self->animations[self->state]);

            if (self->state == ANIM_JUMP) { // init jump physics
                if (self->grounded) {
                    self->jump_velocity = 1250.0f;
                    self->jump_dir = self->move_state;
                } else {
                    self->animations[ANIM_JUMP].curr = self->animations[ANIM_JUMP].last; // hold last frame of jump animation while in air
                }
            }
        }   
    }

    if (self->state == ANIM_SPECIAL_1 && !self->animations[ANIM_SPECIAL_1].finished) {
        float dt = GetFrameTime();

        float step = 1500.0f * dt;
        if (self->facing_left) step = -step;

        if (self->animations[ANIM_SPECIAL_1].curr != self->animations[ANIM_SPECIAL_1].first) {
            float nextX = self->posX + step;
            if (nextX >= -204 && nextX <= 974) {
                self->posX = nextX;
            }
        }

        self->timer -= dt;
        if (self->timer <= 0) {
            self->animations[ANIM_SPECIAL_1].finished = true;   // dash is over, release the lock
        }
    }
    else if (self->state == ANIM_SPECIAL_2 && !self->animations[ANIM_SPECIAL_2].finished) {
        float dt = GetFrameTime();

        float step = 450.0f * dt;
        if (self->facing_left) step = -step;

        float nextX = self->posX + step;
        if (nextX >= -204 && nextX <= 974) {
            self->posX = nextX;
        }
        
        self->timer -= dt;
        if (self->timer <= 0) {
            self->animations[ANIM_SPECIAL_2].finished = true;
        }
    }

    // handle jump physics
    if (self->jump_height > 0 || self->jump_velocity > 0)
    {
        float dt = GetFrameTime();

        self->jump_velocity -= 3200.0f * dt;
        self->jump_height += self->jump_velocity * dt;

        // directional jump
        float nextX = self->posX + self->jump_dir * 6.5f;
        if (nextX >= -204 && nextX <= 974)
        {
            self->posX = nextX;
        }

        // land and cancel any attack animations
        if (self->jump_height <= 0)
        {
            self->jump_height = 0;
            self->jump_velocity = 0;
            self->animations[ANIM_JUMP].finished = true;
            self->animations[ANIM_JUMP_HK].finished = true;
            self->animations[ANIM_JUMP_LK].finished = true;
            self->animations[ANIM_JUMP_LP].finished = true;
            self->animations[ANIM_JUMP_HP].finished = true;
        }
    }

    // special 1 is a low dash: hurtbox = its hitbox. Otherwise the Player.h default.
    if (self->state == ANIM_SPECIAL_1 && !self->animations[ANIM_SPECIAL_1].finished)
        self->hurtbox = self->animations[ANIM_SPECIAL_1].hitboxes[1];
    else
        self->hurtbox = {35, 20, 30, 130};

    int prev_frame = self->animations[self->state].curr;
    animation_update(&self->animations[self->state]);
    // special 2 can hit once per animation frame
    if (self->state == ANIM_SPECIAL_2 && self->animations[ANIM_SPECIAL_2].curr != prev_frame)
        self->hit = false;
}

inline Rectangle thomas_animation_frame(Animation *self, int num_frames_per_row, Texture2D image) {
    int x = (self->curr % num_frames_per_row) * (image.width/4);
    int y = (self->curr / num_frames_per_row) * (image.height/22);

    return (Rectangle) {
        .x = (float)x,
        .y = (float)y,
        .width = (float)image.width/4,
        .height = (float)image.height/22
    };
};
#endif