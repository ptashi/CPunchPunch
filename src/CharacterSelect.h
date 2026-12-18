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
    int playerCount = 2;
    float readyTimer = 0.0f;                  // counts up once everyone is locked in             // 1 = boss mode, 2 = player vs player
    Rectangle backButton = {20, 20, 120, 40}; // top left corner

    void CalculateLayout();
    void Move(int player, int direction);

public:
    void Load();
    void Unload();
    void Update();
    void Draw();
    void Reset();
    void SetPlayerCount(int count) { playerCount = count; }

    bool BothChosen() const { return readyTimer >= 1.0f; } // wait 1 second after locking so picks can be undone
    bool BackPressed() const { return backPressed; }
    int GetPlayer1() const { return cursor[0]; }
    int GetPlayer2() const { return cursor[1]; }
};

#endif
