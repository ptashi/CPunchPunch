#ifndef HITBOX_H
#define HITBOX_H

#include "Player.h"
#include "raylib.h"
#include "Animation.h"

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
    } else if ((!player.locked && player.crouching) || (player.state >= ANIM_CROUCH_LP && player.state <= ANIM_CROUCH_HK)) {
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
    const Animation &anim = p.animations[p.state];
    int frame = anim.curr - anim.first;
    Rectangle hitbox = anim.hitboxes[frame];

    if (hitbox.width <= 0) {
        return false;
    }
    if (frame < 0 || frame >= MAX_HITBOXES) {
        return false;
    }

    float x = hitbox.x;
    float y = hitbox.y;
    if (p.facing_left) {
        x = p.width - hitbox.x - hitbox.width;
    }
    if ((!p.locked && p.crouching) || (p.state >= ANIM_CROUCH_LP && p.state <= ANIM_CROUCH_HK)) {
        y += 50;
    }

    // convert to screen position (scale 2, follow the player)
    out = {
        p.posX + p.anchor + x * 2,
        p.posY - p.jump_height + y * 2,
        hitbox.width * 2,
        hitbox.height * 2

    };
    return true;
}

#endif