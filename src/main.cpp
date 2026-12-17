// initiliaze the game play + window
#include "raylib.h"
#include "HomePage.h"
#include "CharacterSelect.h"
#include "MapSelect.h"
#include "GameState.h"
#include "Gameplay.h"

// keeps track of which screen we are on
enum Screen
{
    HOME,             // homescreen with the logo + start game
    CHARACTER_SELECT, // picking the fighters
    MAP_SELECT,       // picking which arena to fight in
    GAMEPLAY          // the actual fight
};

int main()
{
    InitWindow(1400, 800, "CPunchPunch");
    SetTargetFPS(60);

    HomePage homePage;
    CharacterSelect characterSelect;
    MapSelect mapSelect;
    Gameplay game;
    homePage.Load();
    characterSelect.Load();
    mapSelect.Load();
    game.Load();
    Screen currentScreen = HOME; // start on the homescreen

    while (!WindowShouldClose())
    {
        if (currentScreen == HOME && homePage.StartClicked())
        {
            characterSelect.Reset();
            currentScreen = CHARACTER_SELECT;
        }
        else if (currentScreen == CHARACTER_SELECT)
        {
            characterSelect.Update();

            if (characterSelect.BackPressed())
            {
                currentScreen = HOME;
            }
            else if (characterSelect.BothChosen())
            {
                mapSelect.Reset();
                currentScreen = MAP_SELECT;
            }
        }
        else if (currentScreen == MAP_SELECT)
        {
            mapSelect.Update();

            if (mapSelect.BackPressed())
            {
                characterSelect.Reset();
                currentScreen = CHARACTER_SELECT;
            }
            else if (mapSelect.MapChosen())
            {
                game.SetBackground(mapSelect.GetSelectedTexture()); // send the chosen map to the game
                currentScreen = GAMEPLAY;
            }
        }
        else if (currentScreen == GAMEPLAY && game.BackClicked())
        {
            mapSelect.Reset();
            currentScreen = MAP_SELECT;
        }

        BeginDrawing();
        ClearBackground(BLUE);

        if (currentScreen == HOME)
        {
            homePage.Draw();
        }
        else if (currentScreen == CHARACTER_SELECT)
        {
            characterSelect.Draw();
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
    characterSelect.Unload();
    mapSelect.Unload();
    game.Unload();
    CloseWindow();
    return 0;
}
