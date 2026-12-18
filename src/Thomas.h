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
        .duration_left = 0.1,
        .hitboxes = {{}, {60, 40, 55, 20}},
        .damage = 4,
        .knockback = LightPush
    };
    auto &medium = self->animations[ANIM_MEDIUM_PUNCH];
    medium = self->animations[ANIM_LIGHT_PUNCH];
    medium.speed = 0.115f;
    medium.damage = 6;
    medium.knockback = MediumPush;

    auto &heavy = self->animations[ANIM_HEAVY_PUNCH];
    heavy = medium;
    heavy.speed = 0.15f;
    heavy.damage = 8;
    heavy.knockback = HeavyPush;
}

inline void thomas_animate(Player *self) {
    self->locked = self->state >= ANIM_LIGHT_PUNCH && !self->animations[self->state].finished;
    if (!self->locked) {
        self->next = ANIM_IDLE;
        if (IsKeyPressed(KEY_J)) self->next = ANIM_LIGHT_PUNCH;
        else if (IsKeyPressed(KEY_K)) self->next = ANIM_MEDIUM_PUNCH;
        else if (IsKeyPressed(KEY_L)) self->next = ANIM_HEAVY_PUNCH;
        else self->posX += (IsKeyDown(KEY_H) - IsKeyDown(KEY_F)) * 330 * GetFrameTime();

        if (self->next != self->state || self->next >= ANIM_LIGHT_PUNCH) {
            self->hit = false;
            self->state = self->next;
            animation_reset(&self->animations[self->state]);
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