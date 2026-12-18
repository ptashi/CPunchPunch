// initiliaze the game play + window
#include "raylib.h"
#include "HomePage.h"
#include "MapSelect.h"
#include "GameState.h"
#include "Gameplay.h"
#include "CharacterSelect.h"
#include "SpecialAudio.h"
#include "FightAudio.h"
#include "MusicManager.h"
#include "BossFight.h"

// keeps track of which screen we are on
enum Screen
{
    HOME,             // homescreen with the logo + start game
    CHARACTER_SELECT, // choosing you character
    MAP_SELECT,       // picking which arena to fight in
    GAMEPLAY,         // the actual fight
    BOSS_FIGHT        // 1 player boss fight in the classroom
};

int main()
{
    InitWindow(1400, 800, "CPunchPunch");
    special_audio_load();
    fight_audio_load();
    music_load();
    SetTargetFPS(60);

    HomePage homePage;               // create our HomePage object
    CharacterSelect characterSelect; // create our CharacterSelect object
    MapSelect mapSelect;             // create our MapSelect object
    Gameplay game;                   // create Gameplay object
    BossFight bossFight;             // create BossFight object
    homePage.Load();
    characterSelect.Load();
    mapSelect.Load();
    game.Load();
    bossFight.Load();
    Screen currentScreen = HOME; // start on the homescreen
    bool bossMode = false;       // true when 1 PLAYER was picked on the homescreen

    while (!WindowShouldClose())
    {
        // homescreen -> character select when start game is clicked
        if (currentScreen == HOME && homePage.StartClicked())
        {
            bossMode = (homePage.GetMode() == 2);                // 2 = boss mode (1 PLAYER button)
            characterSelect.SetPlayerCount(bossMode ? 1 : 2);    // boss mode = 1 player
            characterSelect.Reset();                             // clear any picks from last time
            currentScreen = CHARACTER_SELECT;
        }
        // character select -> boss fight (1 player) or map select (2 players)
        else if (currentScreen == CHARACTER_SELECT)
        {
            characterSelect.Update();
            if (characterSelect.BackPressed())
            {
                currentScreen = HOME; // back button / backspace takes us to the homescreen
            }
            else if (characterSelect.BothChosen())
            {
                if (bossMode)
                {
                    bossFight.Start(characterSelect.GetPlayer1()); // straight to the classroom + boss
                    currentScreen = BOSS_FIGHT;
                }
                else
                {
                    mapSelect.Reset();
                    currentScreen = MAP_SELECT;
                }
            }
        }
        else if (currentScreen == MAP_SELECT)
        {
            mapSelect.Update(); // check mouse + arrow keys

            if (mapSelect.BackPressed())
            {
                characterSelect.Reset();          // re-pick fighters
                currentScreen = CHARACTER_SELECT; // back goes to character select
            }
            else if (mapSelect.MapChosen())
            {
                game.Reset();
                game.SetBackground(mapSelect.GetSelectedTexture()); // send the chosen map to the game
                game.StartRound();                                  // play the round start intro
                currentScreen = GAMEPLAY;
            }
        }

        else if (currentScreen == GAMEPLAY && game.HomeClicked())
        {
            mapSelect.Reset();
            currentScreen = HOME;
        }
        else if (currentScreen == GAMEPLAY && game.BackClicked())
        {
            mapSelect.Reset(); // clear the old map choice
            currentScreen = MAP_SELECT;
        }
        else if (currentScreen == BOSS_FIGHT && bossFight.BackClicked())
        {
            currentScreen = HOME; // quit or continue on the win / lose page goes home
        }
        
        if (currentScreen == GAMEPLAY)        music_set(MUSIC_LEVEL);
        else if (currentScreen == BOSS_FIGHT) music_set(MUSIC_BOSS);
        else                                  music_set(MUSIC_NONE);
        music_update();      

        BeginDrawing(); // telling Raylib we are going to draw a new frame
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
        else if (currentScreen == BOSS_FIGHT)
        {
            bossFight.Update();
            bossFight.Draw();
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
    bossFight.Unload();
    music_unload();
    fight_audio_unload();
    special_audio_unload();
    CloseWindow();
    return 0;
}
