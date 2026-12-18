#ifndef BOSSFIGHT_H
#define BOSSFIGHT_H

#include "Animation.h"
#include "Player.h"
#include "raylib.h"

class BossFight
{
public:
    void Load();
    void Unload();
    void Start(int fighter); // call every time a boss fight begins. fighter = CharacterSelect index (1 = Ola, 3 = Thomas)
    void Update();
    void Draw();
    bool BackClicked(); // true when the player quits or clicks continue on the win / lose page

private:
    enum BossState { BOSS_IDLE, BOSS_TALK, BOSS_POINT, BOSS_ITCH };
    enum BossFrame { B_IDLE, B_TALK, B_POINT1, B_POINT2, B_POINT3, B_ITCH1, B_ITCH2, B_ITCH_TALK, B_TURNED, B_COUNT };
    enum Result { RESULT_NONE, RESULT_WON, RESULT_LOST };

    struct Dog
    {
        bool active = false;
        bool knocked = false; // true once the player has hit it
        float x = 0;
        float offY = 0; // pixels above the ground (only used when knocked away)
        float vx = 0;
        float vy = 0;
        float time = 0;
        float fade = 1;
    };

    struct Sky
    {
        bool active = false;
        int type = 0;
        float cx = 0; // center x, also where the warning marker sits
        float y = 0;  // top of the falling text
    };

    static const int DOG_FRAMES = 4;
    static const int SKY_TYPES = 6;
    static const int MAX_SKY = 8;

    Texture2D bossTex[B_COUNT] = {};
    Texture2D dogTex[DOG_FRAMES] = {};
    Texture2D skyTex[SKY_TYPES] = {};
    Texture2D background = {}; // owned by this class, unloaded in Unload
    Texture2D playerSheet = {};
    bool sheetLoaded = false;

    // player
    Player player;
    int character = 1;
    bool canHit = true; // one hit per attack
    float playerFlash = 0;

    // boss
    BossState bossState = BOSS_IDLE;
    float stateTimer = 0;   // counts down, boss picks something new at 0
    float stateElapsed = 0; // counts up from the start of the current state
    bool dogSpawned = false;
    float skyTimer = 0;
    int talkLine = 0;
    float bossHealth = 0;
    float hurtFlash = 0;

    Dog dog;
    Sky sky[MAX_SKY];
    float counterTimer = 0;
    Vector2 counterPos = {0, 0};

    // screens
    Result result = RESULT_NONE;
    bool paused = false;
    bool leaving = false;
    float intro_timer = 0.0f;
    Rectangle pause_button = {20, 20, 140, 40};
    Rectangle resume_button = {0, 0, 360, 60};
    Rectangle quit_button = {0, 0, 360, 60};
    Rectangle continue_button = {0, 0, 360, 60};

    void EnterState(BossState next, float duration);
    void PickNextState();
    void UpdateBoss(float dt);
    void UpdateDog(float dt, Rectangle me);
    void UpdateSky(float dt, Rectangle me);
    void HandlePlayerAttack();
    void SpawnDog();
    void SpawnSky();
    int BossFrameIndex() const;
    int DogFrame() const;
    Rectangle DogRect() const;
    Rectangle SkyRect(const Sky &s) const;
};

#endif
