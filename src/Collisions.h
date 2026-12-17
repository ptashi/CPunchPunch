#ifndef HITBOX_H
#define HITBOX_H

#include "Player.h"
#include "raylib.h"

static Rectangle GetHurtbox(const Player &player)
{
    float x = player.hurtbox.x;
    float y = player.hurtbox.y;
    float height = player.hurtbox.height;

    if (player.facing_left) {
        x = 140 - player.hurtbox.x - player.hurtbox.width;   // mirror it, because the sprite is flipped
    }
    if (player.grounded == false) {
        height -= 35;
    } else if (player.crouching == true) {
        height -= 50;
        y += 50;
    }

    return {
        player.posX + player.anchor + x * 2,                          // *2 because you draw sprites at 2x
        player.posY - player.jump_height + y * 2,           // moves up when jumping
        player.hurtbox.width * 2,
        height * 2
    };
}

static bool GetHitbox(const Player &p, Rectangle &out)
{
    int frame = p.animations[p.state].curr - p.animations[p.state].first;
    float x, y, w, h;   // the box, in sprite-sheet pixels, written facing right

    if (p.state == ANIM_LIGHT_PUNCH && frame == 1) {
        x = 85; y = 40; w = 50; h = 20;
    }
    else if (p.state == ANIM_HEAVY_PUNCH && frame == 2) {
        x = 85; y = 40; w = 55; h = 25;
    }
    else if (p.state == ANIM_LIGHT_KICK && frame == 1) {
        x = 80; y = 70; w = 55; h = 25;
    }
    else if (p.state == ANIM_HEAVY_KICK && frame == 2) {
        x = 70; y = 5; w = 65; h = 50;
    }
    else {
        return false;   // not attacking, or not on the active frame
    }

    // mirror if facing left
    if (p.facing_left) {
        x = 140 - x - w;
    }
    if (p.crouching) {
        y += 50;
    }

    // convert to screen position (scale 2, follow the player)
    out = {
        p.posX + p.anchor + x * 2,
        p.posY - p.jump_height + y * 2,
        w * 2,
        h * 2
    };
    return true;
}

#endif