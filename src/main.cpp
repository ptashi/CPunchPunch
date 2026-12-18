// initiliaze the game play + window
#include "raylib.h"
#include "HomePage.h"
#include "MapSelect.h"
#include "GameState.h"
#include "Gameplay.h"

// keeps track of which screen we are on
enum Screen
{
    HOME,       // homescreen with the logo + start game
    MAP_SELECT, // picking which arena to fight in
    GAMEPLAY    // the actual fight
};

int main()
{
    InitWindow(1400, 800, "CPunchPunch");
    SetTargetFPS(60);

    HomePage homePage;   // create our HomePage object
    MapSelect mapSelect; // create our MapSelect object
    Gameplay game;       // create Gameplay object
    homePage.Load();
    mapSelect.Load();
    game.Load();
    Screen currentScreen = HOME; // start on the homescreen

    while (!WindowShouldClose())
    {
        // homescreen -> map select when start game is clicked
        if (currentScreen == HOME && homePage.StartClicked())
        {
            mapSelect.Reset(); // clear any map picked from last time
            currentScreen = MAP_SELECT;
        }
        else if (currentScreen == MAP_SELECT)
        {
            mapSelect.Update(); // check mouse + arrow keys

            if (mapSelect.BackPressed())
            {
                currentScreen = HOME; // backspace takes us back to the homescreen
            }
            else if (mapSelect.MapChosen())
            {
                game.SetBackground(mapSelect.GetSelectedTexture()); // send the chosen map to the game
                game.Reset();
                currentScreen = GAMEPLAY;
            }
        }

        else if (currentScreen == GAMEPLAY && game.BackClicked())
        {
            mapSelect.Reset(); // clear the old map choice
            currentScreen = MAP_SELECT;
        }

        BeginDrawing(); // telling Raylib we are going to draw a new frame
        ClearBackground(BLUE);

        if (currentScreen == HOME)
        {
            homePage.Draw();
        }
        else if (currentScreen == MAP_SELECT)
        {
            mapSelect.Draw();
        }
        else
        {
            game.Update();
            game.Draw();
        }

        EndDrawing();
    }

    homePage.Unload();
    mapSelect.Unload();
    game.Unload();
    CloseWindow();
    return 0;
}