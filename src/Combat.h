#pragma once

#include "Collisions.h"
#include <algorithm>
#include <cmath>
#include <cstddef>

namespace Combat {
enum class Stance { Standing, Crouching, Airborne };
constexpr int HitstunFrames = 10;

struct Binding {
    AnimState state;
    int key;
    Stance stance = Stance::Standing;
};
inline bool Locked(const Player &player)
{
    const auto &anim = player.animations[player.state];
    return anim.damage > 0 && !anim.finished;
}

// Pass only the moves this fighter supports. The first matching binding wins.
template <std::size_t N>
inline AnimState Select(const Player &player, const Binding (&moves)[N],
                        AnimState fallback, bool (*pressed)(int) = IsKeyPressed)
{
    const auto stance = !player.grounded ? Stance::Airborne :
                        player.crouching ? Stance::Crouching : Stance::Standing;
    for (const auto &move : moves) {
        if (move.state >= 0 && move.state < ANIM_COUNT && move.stance == stance && player.animations[move.state].damage > 0 &&
            pressed(move.key))
            return move.state;
    }
    return fallback;
}
inline bool Transition(Player &player, AnimState next)
{
    if (next < 0 || next >= ANIM_COUNT || Locked(player)) return false;
    auto &anim = player.animations[next];
    if (next == player.state && !anim.damage) return false;
    player.state = next;
    player.hit = false;
    animation_reset(&anim);
    player.locked = Locked(player);
    return true;
}

inline int Strike(Player &attacker, Player &defender)
{
    Rectangle hitbox;
    if (!Locked(attacker) || attacker.hit || !GetHitbox(attacker, hitbox) ||
        !CheckCollisionRecs(hitbox, GetHurtbox(defender))) return 0;

    attacker.hit = true;
    const auto &move = attacker.animations[attacker.state];
    defender.pushRemaining = attacker.facing_left ? -move.knockback : move.knockback;

    // super armor only counts while that move is still active
    const auto &defending = defender.animations[defender.state];
    if (!(defending.super_armor && !defending.finished))
        defender.hitstun = HitstunFrames;

    return static_cast<int>(std::lround(move.damage));
}

inline void ApplyKnockback(Player &player, float dt)
{
    constexpr float speed = 600;
    float step = std::clamp(player.pushRemaining, -speed * dt, speed * dt);
    player.posX += step;
    player.pushRemaining -= step;
}
}
