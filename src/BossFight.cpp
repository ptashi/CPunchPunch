#include "BossFight.h"
#include "Gameplay.h" // Aleks.h and Thomas.h use input_buffer_1 / input_buffer_2 from here
#include "Aleks.h"
#include "Thomas.h"
#include "Collisions.h"

// ---------- SETTINGS: change these to tune the fight ----------
static const char *CLASSROOM_BACKGROUND = "assets/backgrounds/classroom-background.png"; // the classroom
static const char *BOSS_NAME = "THE BOSS";
static const float BOSS_MAX_HEALTH = 200;
static const float PLAYER_MAX_HEALTH = 100; // Player.health starts at 100
static const int LIGHT_DAMAGE = 4;          // damage the player does to the boss
static const int HEAVY_DAMAGE = 8;
static const int DOG_DAMAGE = 12; // damage the boss does to the player
static const int SKY_DAMAGE = 10;

static const float GROUND_Y = 750; // where the fighters' feet are
static const float BOSS_SCALE = 4.0f;
static const float BOSS_X = 868; // top left of the 128x128 boss picture (right side of the screen)
static const float BOSS_Y = 254;

static const float DOG_SCALE = 0.4f;
static const float DOG_GROWL = 0.5f; // the dog stands and growls this long before it runs
static const float DOG_SPEED = 480;

static const float SKY_SPEED = 650;
static const float SKY_GAP = 0.9f; // seconds between sky attacks while he itches

static const float INTRO_HOLD = 1.5f;
static const float INTRO_FADE = 1.0f;

static const char *SKY_FILES[6] = {"semicolon", "cpp", "brackets", "class_dog", "optimize", "ugly_code"};
static const float SKY_SCALE[6] = {4.0f, 1.6f, 1.6f, 1.6f, 1.6f, 1.6f}; // the semicolon is tiny so it is drawn bigger

static const int LINE_COUNT = 5;
static const char *BOSS_LINES[LINE_COUNT] = {
    "This will be on the exam.",
    "Your code does not compile.",
    "Did anyone read the syllabus?",
    "Segmentation fault. Core dumped.",
    "Office hours are over."};

// ---------- helpers ----------

// converts a rectangle measured on the 128x128 boss picture to a screen rectangle
static Rectangle BossArea(float x, float y, float w, float h)
{
    return {BOSS_X + x * BOSS_SCALE, BOSS_Y + y * BOSS_SCALE, w * BOSS_SCALE, h * BOSS_SCALE};
}
static Rectangle BossTorso() { return BossArea(69, 32, 41, 54); } // head and body
static Rectangle BossDesk() { return BossArea(35, 86, 92, 38); }

static float DogW(const Texture2D &t) { return t.width * DOG_SCALE; }
static float DogH(const Texture2D &t) { return t.height * DOG_SCALE; }

// block button for the menus, turns red when hovered
static void DrawMenuButton(const char *text, Rectangle button)
{
    bool hovered = CheckCollisionPointRec(GetMousePosition(), button);
    DrawRectangleRounded(button, 0.3f, 8, hovered ? RED : Fade(BLACK, 0.65f));
    int size = 30;
    DrawText(text, (int)(button.x + (button.width - MeasureText(text, size)) / 2), (int)(button.y + (button.height - size) / 2), size, WHITE);
}

static void DrawHealthBar(Rectangle r, float percent, Color fill, const char *label)
{
    if (percent < 0) percent = 0;
    if (percent > 1) percent = 1;
    DrawText(label, (int)r.x, (int)(r.y - 24), 20, WHITE);
    DrawRectangleRec(r, Fade(BLACK, 0.7f));
    DrawRectangleRec({r.x, r.y, r.width * percent, r.height}, fill);
    DrawRectangleLinesEx(r, 3, WHITE);
}

// ---------- setup ----------

void BossFight::Load()
{
    const char *bossFiles[B_COUNT] = {"idle", "talk", "point1", "point2", "point3", "itch1", "itch2", "itch_talk", "turned"};
    for (int i = 0; i < B_COUNT; i++)
        bossTex[i] = LoadTexture(TextFormat("assets/boss/%s.png", bossFiles[i]));
    for (int i = 0; i < DOG_FRAMES; i++)
        dogTex[i] = LoadTexture(TextFormat("assets/dog/dog%d.png", i + 1));
    for (int i = 0; i < SKY_TYPES; i++)
        skyTex[i] = LoadTexture(TextFormat("assets/sky/%s.png", SKY_FILES[i]));
    background = LoadTexture(CLASSROOM_BACKGROUND);

    float sw = (float)GetScreenWidth();
    float sh = (float)GetScreenHeight();
    resume_button.x = quit_button.x = continue_button.x = (sw - 360) / 2;
    resume_button.y = sh / 2 - 40;
    quit_button.y = sh / 2 + 40;
    continue_button.y = sh / 2 + 40;
}

void BossFight::Unload()
{
    for (int i = 0; i < B_COUNT; i++)
        UnloadTexture(bossTex[i]);
    for (int i = 0; i < DOG_FRAMES; i++)
        UnloadTexture(dogTex[i]);
    for (int i = 0; i < SKY_TYPES; i++)
        UnloadTexture(skyTex[i]);
    UnloadTexture(background);
    if (sheetLoaded)
        UnloadTexture(playerSheet);
}

void BossFight::Start(int fighter)
{
    if (sheetLoaded)
        UnloadTexture(playerSheet);

    character = fighter;
    player = Player();
    if (character == 3)
    {
        thomas_sprite(&playerSheet);
        thomas_init_animations(&player);
    }
    else
    {
        aleks_sprite(&playerSheet);
        aleks_init_animations(&player);
    }
    sheetLoaded = true;
    player.posX = 150;

    SetRandomSeed((unsigned int)(GetTime() * 1000));

    bossHealth = BOSS_MAX_HEALTH;
    dog = Dog();
    for (int i = 0; i < MAX_SKY; i++)
        sky[i] = Sky();
    canHit = true;
    hurtFlash = playerFlash = counterTimer = 0;
    result = RESULT_NONE;
    paused = false;
    leaving = false;
    intro_timer = 0.0f;
    EnterState(BOSS_IDLE, 3.0f); // idles for a while before doing anything
}

// ---------- boss brain ----------

void BossFight::EnterState(BossState next, float duration)
{
    bossState = next;
    stateTimer = duration;
    stateElapsed = 0;
    dogSpawned = false;
    skyTimer = 0;
    if (next == BOSS_TALK)
        talkLine = GetRandomValue(0, LINE_COUNT - 1);
}

void BossFight::PickNextState()
{
    // after doing something he goes back to idle for a bit
    if (bossState != BOSS_IDLE)
    {
        EnterState(BOSS_IDLE, GetRandomValue(15, 30) / 10.0f);
        return;
    }

    int roll = GetRandomValue(0, 99);
    if (roll < 30)
        EnterState(BOSS_TALK, GetRandomValue(18, 25) / 10.0f);
    else if (roll < 65 && !dog.active)
        EnterState(BOSS_POINT, 1.0f); // points, the dog runs out
    else
        EnterState(BOSS_ITCH, 5.0f); // looks away and itches, sky attacks fall
}

void BossFight::UpdateBoss(float dt)
{
    stateTimer -= dt;
    stateElapsed += dt;

    // the dog is sent out when his arm is fully pointing
    if (bossState == BOSS_POINT && !dogSpawned && stateElapsed >= 0.3f)
    {
        SpawnDog();
        dogSpawned = true;
    }

    // sky attacks only fall while he is scratching his head and not looking
    if (bossState == BOSS_ITCH && stateElapsed >= 0.6f && stateTimer >= 0.5f)
    {
        skyTimer -= dt;
        if (skyTimer <= 0)
        {
            SpawnSky();
            skyTimer = SKY_GAP;
        }
    }

    if (stateTimer <= 0)
        PickNextState();
}

int BossFight::BossFrameIndex() const
{
    switch (bossState)
    {
    case BOSS_TALK:
        return ((int)(stateElapsed / 0.18f) % 2 == 0) ? B_TALK : B_IDLE;
    case BOSS_POINT:
    {
        int f = (int)(stateElapsed / 0.15f);
        if (f > 2)
            f = 2;
        return B_POINT1 + f;
    }
    case BOSS_ITCH:
    {
        if (stateElapsed < 0.6f || stateTimer < 0.5f)
            return B_TURNED; // turns away, then turns back
        static const int cycle[4] = {B_ITCH1, B_ITCH2, B_ITCH_TALK, B_ITCH2};
        return cycle[(int)(stateElapsed / 0.2f) % 4];
    }
    default:
        return B_IDLE;
    }
}

// ---------- dog ----------

void BossFight::SpawnDog()
{
    dog = Dog();
    dog.active = true;
    dog.x = BossDesk().x - 40;
}

int BossFight::DogFrame() const
{
    if (dog.knocked)
        return 3;
    if (dog.time < DOG_GROWL)
        return 0; // standing and growling
    static const int run[4] = {1, 2, 3, 2};
    return run[(int)((dog.time - DOG_GROWL) / 0.1f) % 4];
}

Rectangle BossFight::DogRect() const
{
    float w = DogW(dogTex[0]);
    float h = DogH(dogTex[0]);
    return {dog.x + w * 0.1f, GROUND_Y + dog.offY - h * 0.9f, w * 0.8f, h * 0.9f};
}

void BossFight::UpdateDog(float dt, Rectangle me)
{
    if (!dog.active)
        return;
    dog.time += dt;

    if (dog.knocked)
    {
        // the player hit it: it gets thrown back and fades out, no damage
        dog.x += dog.vx * dt;
        dog.offY += dog.vy * dt;
        dog.vy += 1800 * dt;
        dog.fade -= dt * 2.5f;
        if (dog.fade <= 0)
            dog.active = false;
    }
    else if (dog.time >= DOG_GROWL)
    {
        dog.x -= DOG_SPEED * dt;
        if (CheckCollisionRecs(DogRect(), me))
        {
            player.health -= DOG_DAMAGE;
            playerFlash = 0.2f;
            dog.active = false;
        }
        else if (dog.x + DogW(dogTex[0]) < -50)
            dog.active = false;
    }
}

// ---------- sky attacks ----------

Rectangle BossFight::SkyRect(const Sky &s) const
{
    float w = skyTex[s.type].width * SKY_SCALE[s.type];
    float h = skyTex[s.type].height * SKY_SCALE[s.type];
    return {s.cx - w / 2, s.y, w, h};
}

void BossFight::SpawnSky()
{
    for (int i = 0; i < MAX_SKY; i++)
    {
        if (sky[i].active)
            continue;

        Rectangle me = GetHurtbox(player);
        float cx = me.x + me.width / 2 + GetRandomValue(-200, 200); // lands near the player, so they have to move
        if (cx < 60) cx = 60;
        if (cx > BossDesk().x) cx = BossDesk().x;

        sky[i].active = true;
        sky[i].type = GetRandomValue(0, SKY_TYPES - 1);
        sky[i].cx = cx;
        sky[i].y = -skyTex[sky[i].type].height * SKY_SCALE[sky[i].type] - 10;
        return;
    }
}

void BossFight::UpdateSky(float dt, Rectangle me)
{
    for (int i = 0; i < MAX_SKY; i++)
    {
        if (!sky[i].active)
            continue;

        sky[i].y += SKY_SPEED * dt;
        Rectangle r = SkyRect(sky[i]);
        Rectangle inner = {r.x + r.width * 0.1f, r.y + r.height * 0.1f, r.width * 0.8f, r.height * 0.8f};

        if (CheckCollisionRecs(inner, me))
        {
            player.health -= SKY_DAMAGE;
            playerFlash = 0.2f;
            sky[i].active = false;
        }
        else if (r.y + r.height >= GROUND_Y)
            sky[i].active = false; // missed, the player dodged it
    }
}

// ---------- player attacks ----------

void BossFight::HandlePlayerAttack()
{
    Rectangle hit;
    if (!GetHitbox(player, hit))
    {
        canHit = true; // the attack is over, the next one can hit again
        return;
    }
    if (!canHit)
        return;

    if (dog.active && !dog.knocked && CheckCollisionRecs(hit, DogRect()))
    {
        // counter: hit the dog before it hits you
        dog.knocked = true;
        dog.vx = 700;
        dog.vy = -600;
        counterTimer = 0.8f;
        counterPos = {dog.x, GROUND_Y - DogH(dogTex[0]) - 20};
        canHit = false;
    }
    else if (CheckCollisionRecs(hit, BossTorso()) || CheckCollisionRecs(hit, BossDesk()))
    {
        bool heavy = player.state == ANIM_HEAVY_PUNCH || player.state == ANIM_HEAVY_KICK;
        bossHealth -= heavy ? HEAVY_DAMAGE : LIGHT_DAMAGE;
        hurtFlash = 0.15f;
        canHit = false;
    }
}

// ---------- main update / draw ----------

void BossFight::Update()
{
    if (result != RESULT_NONE)
        return; // waiting for continue

    // round start intro, nobody can move until it finishes
    if (intro_timer < INTRO_HOLD + INTRO_FADE)
    {
        intro_timer += GetFrameTime();
        return;
    }

    // pause button or P toggles pause
    if (IsKeyPressed(KEY_P) || (CheckCollisionPointRec(GetMousePosition(), pause_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)))
        paused = !paused;
    else if (paused && CheckCollisionPointRec(GetMousePosition(), resume_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        paused = false;
    else if (paused && CheckCollisionPointRec(GetMousePosition(), quit_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        paused = false;
        leaving = true;
    }
    if (paused)
        return;

    float dt = GetFrameTime();

    // player
    if (character == 3)
        thomas_animate(&player);
    else
        aleks_animate(&player);
    player.facing_left = false; // the boss is always on the right

    // keep the player from walking into the boss
    Rectangle me = GetHurtbox(player);
    float limit = BossTorso().x - 40;
    if (me.x + me.width > limit)
        player.posX -= me.x + me.width - limit;
    me = GetHurtbox(player);

    HandlePlayerAttack();
    UpdateBoss(dt);
    UpdateDog(dt, me);
    UpdateSky(dt, me);

    hurtFlash -= dt;
    playerFlash -= dt;
    counterTimer -= dt;

    if (bossHealth <= 0)
        result = RESULT_WON;
    else if (player.health <= 0)
        result = RESULT_LOST;

    if (result != RESULT_NONE)
    {
        dog.active = false;
        for (int i = 0; i < MAX_SKY; i++)
            sky[i].active = false;
    }
}

void BossFight::Draw()
{
    int sw = GetScreenWidth();
    int sh = GetScreenHeight();

    // classroom
    DrawTexturePro(background, {0, 0, (float)background.width, (float)background.height},
                   {0, 0, (float)sw, (float)sh}, {0, 0}, 0.0f, WHITE);

    // boss
    Color bossTint = hurtFlash > 0 ? Color{255, 110, 110, 255} : WHITE;
    int bossFrame = result == RESULT_WON ? B_TURNED : BossFrameIndex();
    if (result == RESULT_WON)
        bossTint = GRAY;
    DrawTextureEx(bossTex[bossFrame], {BOSS_X, BOSS_Y}, 0, BOSS_SCALE, bossTint);

    // speech bubble while he talks
    if (bossState == BOSS_TALK && result == RESULT_NONE)
    {
        const char *line = BOSS_LINES[talkLine];
        int tw = MeasureText(line, 20);
        float bx = BOSS_X + 80 * BOSS_SCALE - tw / 2.0f - 12;
        float by = BOSS_Y + 32 * BOSS_SCALE - 80;
        if (bx + tw + 24 > sw - 10)
            bx = sw - 10 - tw - 24;
        DrawRectangleRounded({bx, by, tw + 24.0f, 44}, 0.3f, 8, WHITE);
        DrawText(line, (int)bx + 12, (int)by + 12, 20, BLACK);
    }

    // warning markers on the ground where sky attacks will land
    for (int i = 0; i < MAX_SKY; i++)
    {
        if (!sky[i].active)
            continue;
        Rectangle r = SkyRect(sky[i]);
        float progress = (r.y + r.height) / GROUND_Y;
        if (progress < 0) progress = 0;
        if (progress > 1) progress = 1;
        DrawEllipse((int)sky[i].cx, (int)GROUND_Y - 4, r.width / 2 + 10, 12, Fade(RED, 0.2f + 0.5f * progress));
    }

    // player
    Rectangle src = (character == 3) ? thomas_animation_frame(&player.animations[player.state], 4, playerSheet)
                                     : aleks_animation_frame(&player.animations[player.state], 4, playerSheet);
    player.anchor = 0.0;
    Rectangle dst = {player.posX, player.posY - player.jump_height, src.width * 2, src.height * 2};
    DrawTexturePro(playerSheet, src, dst, {0, 0}, 0.0f, playerFlash > 0 ? Color{255, 110, 110, 255} : WHITE);

    // dog
    if (dog.active)
    {
        const Texture2D &t = dogTex[DogFrame()];
        Rectangle d = {dog.x, GROUND_Y + dog.offY - DogH(t), DogW(t), DogH(t)};
        DrawTexturePro(t, {0, 0, (float)t.width, (float)t.height}, d, {0, 0}, 0.0f, Fade(WHITE, dog.fade));
    }

    // sky attacks
    for (int i = 0; i < MAX_SKY; i++)
    {
        if (!sky[i].active)
            continue;
        Rectangle r = SkyRect(sky[i]);
        DrawTextureEx(skyTex[sky[i].type], {r.x, r.y}, 0, SKY_SCALE[sky[i].type], WHITE);
    }

    // "COUNTER!" popup
    if (counterTimer > 0)
    {
        int y = (int)(counterPos.y - (0.8f - counterTimer) * 60);
        DrawText("COUNTER!", (int)counterPos.x + 2, y + 2, 30, BLACK);
        DrawText("COUNTER!", (int)counterPos.x, y, 30, YELLOW);
    }

    // health bars
    const char *playerLabel = character == 3 ? "P1 - THOMAS" : "P1 - OLA";
    DrawHealthBar({20, 100, 420, 26}, player.health / PLAYER_MAX_HEALTH, SKYBLUE, playerLabel);
    DrawHealthBar({sw - 440.0f, 100, 420, 26}, bossHealth / BOSS_MAX_HEALTH, RED, BOSS_NAME);

    // pause button, turns red when hovered
    Color pause_color = CheckCollisionPointRec(GetMousePosition(), pause_button) ? RED : WHITE;
    DrawText("|| PAUSE", (int)pause_button.x + 10, (int)pause_button.y + 8, 25, pause_color);

    // round start intro
    if (intro_timer < INTRO_HOLD + INTRO_FADE)
    {
        float fade = 1.0f;
        if (intro_timer > INTRO_HOLD)
            fade = 1.0f - (intro_timer - INTRO_HOLD) / INTRO_FADE;

        DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.7f * fade));
        const char *text = "BOSS FIGHT";
        int size = intro_timer < 0.3f ? (int)(60 + 100 * intro_timer) : 90;
        int x = (sw - MeasureText(text, size)) / 2;
        int y = (sh - size) / 2;
        DrawText(text, x + 4, y + 4, size, Fade(BLACK, fade));
        DrawText(text, x, y, size, Fade(ORANGE, fade));
    }

    // pause menu
    if (paused)
    {
        DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.6f));
        DrawText("PAUSED", (sw - MeasureText("PAUSED", 60)) / 2, sh / 3 - 30, 60, WHITE);
        DrawMenuButton("RESUME", resume_button);
        DrawMenuButton("QUIT", quit_button);
    }

    // win / lose page on top of everything
    if (result != RESULT_NONE)
    {
        DrawRectangle(0, 0, sw, sh, Fade(BLACK, 0.8f));
        const char *msg = result == RESULT_WON ? "BOSS DEFEATED!" : "YOU LOST";
        DrawText(msg, (sw - MeasureText(msg, 70)) / 2, sh / 3, 70, result == RESULT_WON ? GREEN : RED);
        DrawMenuButton("CONTINUE", continue_button);
    }
}

bool BossFight::BackClicked()
{
    bool continued = result != RESULT_NONE &&
                     ((CheckCollisionPointRec(GetMousePosition(), continue_button) && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) ||
                      IsKeyPressed(KEY_ENTER));
    if (continued || leaving)
    {
        leaving = false;
        return true;
    }
    return false;
}
