#ifndef THOMAS_H
#define THOMAS_H

#include "Animation.h"
#include "Combat.h"
#include "raylib.h"
#include <vector>

inline void thomas_sprite(Texture2D *sheet) {
    Image sprite_sheet = LoadImage("assets/sprites/thomas.png");
    *sheet = LoadTextureFromImage(sprite_sheet);
    UnloadImage(sprite_sheet);
}

inline void thomas_init_animations(Player *self, Combat::Keys keys) {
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
        .duration_left = 0.1,
        .hitboxes = {{}, {60, 40, 55, 20}},
        .attack = Combat::Move(Combat::LightPunch, keys.lightPunch)
    };

}

inline void thomas_animate(Player *self) {
    self->locked = Combat::Locked(*self);
    if (!self->locked) {
        self->next = Combat::Select(*self, ANIM_IDLE);
        if (self->next == ANIM_IDLE)
            self->posX += (IsKeyDown(KEY_H) - IsKeyDown(KEY_F)) * 330 * GetFrameTime();
        Combat::Transition(*self, self->next);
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
