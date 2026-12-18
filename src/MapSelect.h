#ifndef MAPSELECT_H
#define MAPSELECT_H

#include "raylib.h"

class MapSelect
{
private:
    static const int MAP_COUNT = 5;
    Texture2D maps[MAP_COUNT] = {};
    const char *mapNames[MAP_COUNT] = {"FAIRFIELD WAY", "NORTH RESIDENCE HALL", "JOHN ROWE CENTER", "JORGENSEN ROAD", "STUDENT UNION"};
    Rectangle thumbRects[MAP_COUNT] = {}; // where each thumbnail is drawn
    Font titleFont = {};

    int highlighted = 0; // the map the player is hovering / arrowed onto
    int selected = -1;   // the map the player confirmed (-1 = none yet)
    bool backPressed = false;
    Rectangle backButton = {20, 20, 120, 40}; // back button
    void CalculateLayout();                   // works out thumbnail positions for the current window size

public:
    void Load();
    void Unload();
    void Update(); // handles mouse + keyboard input
    void Draw();

    bool MapChosen() const { return selected != -1; }
    bool BackPressed() const { return backPressed; }
    int GetSelectedMap() const { return selected; }
    Texture2D GetSelectedTexture() const { return maps[selected]; }
    void Reset()
    {
        selected = -1;
        backPressed = false;
    }
};

#endif
