#pragma once

#include "Collisions.h"
#include <algorithm>

namespace Combat {
struct Keys {
    int lightPunch, mediumPunch, heavyPunch, lightKick, heavyKick;
};

struct Impact {
    int damage;
    float knockback;
};

inline constexpr Impact LightPunch{4, 18}, MediumPunch{6, 48}, HeavyPunch{8, 96};
inline constexpr Impact LightKick{5, 18}, HeavyKick{9, 96};

constexpr Attack Move(Impact impact, int key, Stance stance = Stance::Standing)
{
    return {impact.damage, impact.knockback, key, stance};
}

inline bool Locked(const Player &player)
{
    const auto &anim = player.animations[player.state];
    return anim.attack.damage > 0 && !anim.finished;
}

// First matching move wins. Commands require an explicit request from the input buffer.
inline AnimState Select(const Player &player, AnimState fallback, bool (*pressed)(int) = IsKeyPressed)
{
    const auto stance = !player.grounded ? Stance::Airborne :
                        player.crouching ? Stance::Crouching : Stance::Standing;
    for (int i = 0; i < ANIM_COUNT; ++i) {
        const auto &move = player.animations[i].attack;
        if (move.damage > 0 && move.stance == stance && pressed(move.key))
            return static_cast<AnimState>(i);
    }
    return fallback;
}

inline bool Transition(Player &player, AnimState next)
{
    if (Locked(player)) return false;
    auto &anim = player.animations[next];
    if (next == player.state && !anim.attack.damage) return false;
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
    const auto &move = attacker.animations[attacker.state].attack;
    defender.pushRemaining = attacker.facing_left ? -move.knockback : move.knockback;
    return move.damage;
}

inline void ApplyKnockback(Player &player, float dt)
{
    constexpr float speed = 600;
    float step = std::clamp(player.pushRemaining, -speed * dt, speed * dt);
    player.posX += step;
    player.pushRemaining -= step;
}
}
