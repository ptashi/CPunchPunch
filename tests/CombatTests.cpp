#include "Gameplay.h"
#include "Aleks.h"
#include "Thomas.h"
#include "Combat.h"
#include <cassert>

int main()
{
    Player a{}, b{};
    aleks_init_animations(&a);
    thomas_init_animations(&b);
    constexpr Combat::Binding punches[] = {{ANIM_LIGHT_PUNCH, KEY_J}};
    constexpr Combat::Binding kicks[] = {
        {ANIM_HEAVY_KICK, KEY_C},
        {ANIM_CROUCH_HK, KEY_C, Combat::Stance::Crouching},
        {ANIM_JUMP_HK, KEY_C, Combat::Stance::Airborne}
    };
    auto unavailable = [](int k) { return k == KEY_A || k == KEY_K || k == KEY_L; };
    assert(Combat::Select(a, kicks, ANIM_IDLE, unavailable) == ANIM_IDLE);
    assert(Combat::Select(b, punches, ANIM_IDLE, unavailable) == ANIM_IDLE);
    assert(Combat::Select(b, punches, ANIM_IDLE, [](int k){ return k == KEY_J; }) == ANIM_LIGHT_PUNCH);
    auto kick = [](int k){ return k == KEY_C; };
    a.crouching = true;
    assert(Combat::Select(a, kicks, ANIM_IDLE, kick) == ANIM_CROUCH_HK);
    a.crouching = false;
    a.grounded = false;
    assert(Combat::Select(a, kicks, ANIM_IDLE, kick) == ANIM_JUMP_HK);
    a.grounded = true;
    assert(Combat::Select(a, kicks, ANIM_IDLE, kick) == ANIM_HEAVY_KICK);

    b.posX = 80;
    b.facing_left = true;
    b.anchor = -92;
    Combat::Transition(b, ANIM_LIGHT_PUNCH);
    assert(!Combat::Transition(b, ANIM_IDLE));
    assert(Combat::Strike(b, a) == 0);
    b.animations[b.state].curr += 2;
    Round round;
    round.ApplyHits({0, Combat::Strike(b, a)});
    assert(round.GetFighter(0).health == 96 && a.pushRemaining == -18);
    assert(Combat::Strike(b, a) == 0);
    Combat::ApplyKnockback(a, 1);
    assert(a.posX == -18 && a.pushRemaining == 0);
    b.animations[b.state].finished = true;
    Combat::Transition(b, ANIM_LIGHT_PUNCH);
    b.animations[b.state].curr += 2;
    assert(Combat::Strike(b, a) == 4);

    Player custom{};
    auto &move = custom.animations[ANIM_HEAVY_PUNCH];
    constexpr Combat::Binding customMoves[] = {{ANIM_HEAVY_PUNCH, KEY_A}};
    move.damage = 13;
    move.knockback = 37;
    move.hitboxes[0] = {60, 40, 55, 20};
    Combat::Transition(custom, Combat::Select(custom, customMoves, ANIM_IDLE, unavailable));
    assert(Combat::Strike(custom, b) == 13 && b.pushRemaining == 37);
}
