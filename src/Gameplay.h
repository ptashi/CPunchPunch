#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#include "Animation.h"
#include "Player.h"
#include "Round.h"
#include "raylib.h"
#include <vector>

struct Stage
{
    int posX = 0;
    int posY = 600;
    int width = 1500;
    int height = 100;
};

struct Character; // defined in Characters.h

class Gameplay
{
public:
    void Load();
    void Unload();
    void Reset();
    void Update();
    void Draw();
    void SetBackground(Texture2D new_background); // main sends us the map picked on map select
    bool HomeClicked() const;
    bool BackClicked();                           // true when continue is clicked on the forfeit page
    void StartRound() { intro_timer = 0.0f; }     // replay the round start intro
    void SetCharacters(int p1_id, int p2_id);

private:
    Texture2D p1_character_sheet = {};
    Texture2D p2_character_sheet = {};
    const Character *p1_char = nullptr;
    const Character *p2_char = nullptr;
    Texture2D background = {}; // the arena we are fighting in (owned by MapSelect, dont unload here)
    Player player1;
    Player player2;
    Stage stage;
    Round round;
    bool Finished() const {
        return round.TimeExpired() || !round.GetFighter(0).health || !round.GetFighter(1).health;
    }
    Rectangle replay = {0, 0, 360, 60};

    // pause menu
    Rectangle pause_button = {20, 140, 140, 40}; // top left corner
    Rectangle resume_button = {0, 0, 360, 60};  // pause menu buttons, positioned in Draw
    Rectangle controls_button = {0, 0, 360, 60};
    Rectangle quit_button = {0, 0, 360, 60};
    Rectangle controls_back_button = {0, 0, 360, 60}; // back button on the controls page
    bool paused = false;
    bool show_controls = false; // true when the controls page is open

    // forfeit page
    bool forfeited = false;                      // true after someone quits from the pause menu
    Rectangle continue_button = {0, 0, 360, 60}; // button on the forfeit page, positioned in Draw

    // round start intro
    float intro_timer = 0.0f; // counts up during the "ROUND START" intro

    // TESTING ONLY: hurtbox/hitbox toggle, delete these 2 lines when done testing
    bool show_boxes = true;
    Rectangle boxes_button = {0, 140, 220, 40}; // top right corner, x is set in Update

    // test animations
    // Animation animations[ANIM_COUNT];
    // AnimState state = ANIM_IDLE;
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