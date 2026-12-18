#ifndef THOMAS_H
#define THOMAS_H

#include "Animation.h"
#include "Player.h"
#include "raylib.h"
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
        .damage = 5.5
    };
    self->animations[ANIM_HEAVY_PUNCH] = {
        .first = 8,
        .last = 11,
        .curr = 8,
        .dir = 1,
        .finished = false,
        .speed = 0.095,
        .duration_left = 0.1
    };
    self->animations[ANIM_LIGHT_KICK] = {
        .first = 12,
        .last = 14,
        .curr = 12,
        .dir = 1,
        .finished = false,
        .speed = 0.096,
        .duration_left = 0.1
    };
    self->animations[ANIM_HEAVY_KICK] = {
        .first = 16,
        .last = 19,
        .curr = 16,
        .dir = 1,
        .finished = false,
        .speed = .095,
        .duration_left = 0.1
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
        .duration_left = 0.1
    };
    self->animations[ANIM_CROUCH_HK] = {
        .first = 28,
        .last = 31,
        .curr = 28,
        .dir = 1,
        .finished = false,
        .speed = 0.107,
        .duration_left = 0.1
    };
    self->animations[ANIM_JUMP] = {
        .first = 32,
        .last = 32,
        .curr = 32,
        .dir = 1,
        .finished = false,
        .speed = 0.05,
        .duration_left = 0.1
    };
}

inline void thomas_animate(Player *self) {
    // If enum value of state is greather than or equal to light punch and animation is not finished, locked is set to true and player is not actionable
    // until action and animation finish.
    self->locked = self->state >= ANIM_LIGHT_PUNCH && !self->animations[self->state].finished;
    // No input = 0, right arrow key = 1, left arrow key = -1
    self->move_state = IsKeyDown(KEY_RIGHT) - IsKeyDown(KEY_LEFT);
    // Self explanatory
    self->grounded = self->jump_height <= 0;
    self->crouching = IsKeyDown(KEY_DOWN) && self->grounded;
    
    if (!self->locked) {
        if (!self->grounded)
        {
            self->next = ANIM_JUMP;
            // if (IsKeyPressed(KEY_X))
            // {
            //     self->next = ANIM_JUMP_LK;
            // }
            // else if (self->input_step_2 == 3 && IsKeyPressed(KEY_C))
            // {
            //     // self->animations[ANIM_SPECIAL_2].curr = self->animations[ANIM_SPECIAL_2].first + 3;
            //     // self->animations[ANIM_SPECIAL_2].duration_left = self->animations[ANIM_SPECIAL_2].speed;
            //     self->next = ANIM_SPECIAL_2;
            //     self->input_step_2 = 0;
            // }
            // else if (IsKeyPressed(KEY_C))
            // {
            //     self->next = ANIM_JUMP_HK;
            // }
        }
        else if (IsKeyPressed(KEY_UP))
        {
            self->next = ANIM_JUMP;
        }
        else if (self->crouching)
        {
            self->next = ANIM_CROUCH;
            // if (IsKeyPressed(KEY_S))
            // {
            //     self->next = ANIM_CROUCH_LP;
            // }
            // else if (IsKeyPressed(KEY_D))
            // {
            //     self->next = ANIM_CROUCH_HP;
            // }
            if (IsKeyPressed(KEY_X))
            {
                self->next = ANIM_CROUCH_LK;
            }
            else if (IsKeyPressed(KEY_C))
            {
                self->next = ANIM_CROUCH_HK;
            }
        } else {
            self->next = ANIM_IDLE;
            if (IsKeyPressed(KEY_S)) {
                self->next = ANIM_LIGHT_PUNCH;
            }
            else if (IsKeyPressed(KEY_D)) {
                self->next = ANIM_HEAVY_PUNCH;
            }
            else if (IsKeyPressed(KEY_X)) {
                self->next = ANIM_LIGHT_KICK;
            }
            else if (IsKeyPressed(KEY_C)) {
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

        if (self->special2 && !self->animations[ANIM_SPECIAL_2].finished) {
            float dt = GetFrameTime();
            int frame = self->animations[ANIM_SPECIAL_2].curr - self->animations[ANIM_SPECIAL_2].first;

            if (frame <= 4) {
                self->jump_velocity += 2500.0f * dt;
                self->jump_height += self->jump_velocity * dt;
                if (!self->facing_left) self->posX += self->velocity * dt;
                else self->posX -= self->velocity * dt;
            } else {
                if (self->jump_velocity > 0) {
                    self->jump_velocity = -1500.0f;
                }
                self->jump_velocity -= 3200.0f * dt;
                self->jump_height += self->jump_velocity * dt;
            }

            if (self->jump_height <= 0 && frame > 5)
            {
                self->special2 = false;
                self->velocity = 0;
                self->jump_height = 0;
                self->jump_velocity = 0;
            }
        }
        // handle jump physics
        else if (self->jump_height > 0 || self->jump_velocity > 0)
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
    }
    animation_update(&self->animations[self->state]);
}

inline Rectangle thomas_animation_frame(Animation *self, int num_frames_per_row, Texture2D image) {
    int x = (self->curr % num_frames_per_row) * (image.width/4);
    int y = (self->curr / num_frames_per_row) * (image.height/9);

    return (Rectangle) {
        .x = (float)x,
        .y = (float)y,
        .width = (float)image.width/4,
        .height = (float)image.height/9
    };
};
#endif