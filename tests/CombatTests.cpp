#include "Aleks.h"
#include "Thomas.h"
#include "Round.h"
#include <cassert>

int main()
{
    Player a{}, b{};
    aleks_init_animations(&a, {KEY_S, KEY_A, KEY_D, KEY_X, KEY_C});
    thomas_init_animations(&b, {KEY_J, KEY_K, KEY_L, KEY_N, KEY_M});
    auto unavailable = [](int k) { return k == KEY_A || k == KEY_K || k == KEY_L; };
    assert(Combat::Select(a, ANIM_IDLE, unavailable) == ANIM_IDLE);
    assert(Combat::Select(b, ANIM_IDLE, unavailable) == ANIM_IDLE);
    assert(Combat::Select(b, ANIM_IDLE, [](int k){ return k == KEY_J; }) == ANIM_LIGHT_PUNCH);
    auto kick = [](int k){ return k == KEY_C; };
    a.crouching = true;
    assert(Combat::Select(a, ANIM_IDLE, kick) == ANIM_CROUCH_HK);
    a.crouching = false;
    a.grounded = false;
    assert(Combat::Select(a, ANIM_IDLE, kick) == ANIM_JUMP_HK);
    a.grounded = true;
    assert(Combat::Select(a, ANIM_IDLE, kick) == ANIM_HEAVY_KICK);

    b.posX = 100;
    b.facing_left = true;
    b.anchor = -92;
    Combat::Transition(b, ANIM_LIGHT_PUNCH);
    assert(!Combat::Transition(b, ANIM_IDLE));
    assert(Combat::Strike(b, a) == 0);
    ++b.animations[b.state].curr;
    Round round;
    round.ApplyHits({0, Combat::Strike(b, a)});
    assert(round.GetFighter(0).health == 96 && a.pushRemaining == -18);
    assert(Combat::Strike(b, a) == 0);
    Combat::ApplyKnockback(a, 1);
    assert(a.posX == -18 && a.pushRemaining == 0);
    b.animations[b.state].finished = true;
    Combat::Transition(b, ANIM_LIGHT_PUNCH);
    ++b.animations[b.state].curr;
    assert(Combat::Strike(b, a) == 4);

    Player custom{};
    auto &move = custom.animations[ANIM_MEDIUM_PUNCH];
    move.attack = Combat::Move({13, 37}, KEY_A);
    move.hitboxes[0] = {60, 40, 55, 20};
    Combat::Transition(custom, Combat::Select(custom, ANIM_IDLE, unavailable));
    assert(Combat::Strike(custom, b) == 13 && b.pushRemaining == 37);
}
