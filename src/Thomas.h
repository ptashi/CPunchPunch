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
        .speed = 0.085,
        .duration_left = 0.1
    };
}

inline void thomas_animate(Player *self) {
    self->locked = self->state >= ANIM_LIGHT_PUNCH && !self->animations[self->state].finished;
    
    if (!self->locked) {
        self->next = ANIM_IDLE;
        if (IsKeyPressed(KEY_S)) {
            self->next = ANIM_LIGHT_PUNCH;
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
    }
    animation_update(&self->animations[self->state]);
}

inline Rectangle thomas_animation_frame(Animation *self, int num_frames_per_row, Texture2D image) {
    int x = (self->curr % num_frames_per_row) * (image.width/4);
    int y = (self->curr / num_frames_per_row) * (image.height/3); // aleks = 20

    return (Rectangle) {
        .x = (float)x,
        .y = (float)y,
        .width = (float)image.width/4,
        .height = (float)image.height/3 // aleks = 20
    };
};
#endif