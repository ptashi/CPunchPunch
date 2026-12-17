#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#include "Animation.h"
#include "Player.h"
#include "raylib.h"
#include "Round.h"

class Gameplay
{
public:
    void Load();
    void Unload();
    void Update();
    void Draw();
    void SetBackground(Texture2D new_background); // main sends us the map picked on map select
    bool BackClicked() const;
    bool HomeClicked() const;
    bool Finished() const {
        return round.TimeExpired() || !round.GetFighter(0).health || !round.GetFighter(1).health;
    }
    void Reset();

private:
    Texture2D p1_character_sheet;
    Texture2D p2_character_sheet;
    Texture2D background = {}; // the arena we are fighting in (owned by MapSelect, dont unload here)
    Player player1;
    Player player2;
    Round round;
    Rectangle back_button = {20, 138, 120, 40};
    Rectangle replay = {530, 330, 340, 64};
    Rectangle home = {530, 414, 340, 64};

};

inline void input_buffer_1(Player *self)
{
    if (self->input_step_1 > 0)
    {
        self->input_timer_1 -= GetFrameTime();
        if (self->input_timer_1 <= 0)
        {
            self->input_step_1 = 0;
        }
    }
};

inline void input_buffer_2(Player *self)
{
    if (self->input_step_2 > 0)
    {
        self->input_timer_2 -= GetFrameTime();
        if (self->input_timer_2 <= 0)
        {
            self->input_step_2 = 0;
        }
    }
};

#endif
