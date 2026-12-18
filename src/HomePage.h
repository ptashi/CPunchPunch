// This files defines what our HomeScreen class can do

#ifndef HOMEPAGE_H
#define HOMEPAGE_H

#include "raylib.h"

class HomePage
{
private:
    // Rectangle name = {x, y, width, height};
    Rectangle startButton = {0, 0, 200, 60}; // keep it 0 for now so i can adjust the screenwidth
    float hoverDuration = 0.0f;
    Font titleFont = {};
    Texture2D background = {};              // BackgroundLoading.png
    Texture2D logo = {};                    // logo1.png
    Rectangle pvpButton = {0, 0, 330, 60};  // player vs player
    Rectangle bossButton = {0, 0, 330, 60}; // boss mode
    int selectedMode = 0;                   // 0 = none picked, 1 = player vs player, 2 = boss mode

public:
    void Draw();         // this is to display the home screen
    bool StartClicked(); // this is a check for the start game button
    bool PvpClicked();   // check for the player vs player button
    bool BossClicked();  // check for the boss mode button
    void Load();
    void Unload();
    int GetMode() const { return selectedMode; } // 0 = none, 1 = player vs player, 2 = boss mode
};

#endif
