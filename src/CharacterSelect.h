#ifndef CHARACTERSELECT_H
#define CHARACTERSELECT_H

#include "raylib.h"

class CharacterSelect
{
private:
    static const int CHAR_COUNT = 4;
    Texture2D icons[CHAR_COUNT] = {};
    const char *names[CHAR_COUNT] = {"JOHN", "ALEKS", "PEMA", "THOMAS"};
    const bool available[CHAR_COUNT] = {false, true, false, true}; // flip to true when a fighter is ready
    Rectangle cards[CHAR_COUNT] = {};
    Font titleFont = {};

    // index 0 = player 1, index 1 = player 2
    int cursor[2] = {1, 3};
    bool locked[2] = {false, false};
    bool backPressed = false;

    void CalculateLayout();
    void Move(int player, int direction);

public:
    void Load();
    void Unload();
    void Update();
    void Draw();
    void Reset();

    bool BothChosen() const { return locked[0] && locked[1]; }
    bool BackPressed() const { return backPressed; }
    int GetPlayer1() const { return cursor[0]; }
    int GetPlayer2() const { return cursor[1]; }
};

#endif
