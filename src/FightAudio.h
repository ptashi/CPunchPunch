#ifndef FIGHT_AUDIO_H
#define FIGHT_AUDIO_H

#include "raylib.h"

// Slot 0 = Aleks (P1), slot 1 = Thomas (P2). This matches Gameplay::Load().
inline Sound fight_hurt_sfx[2];
inline Sound fight_death_sfx[2];
inline Sound fight_victory_sfx[2];

// Seconds of silence after the death sound ends before the victory sound plays.
inline const float FIGHT_VICTORY_GAP = 0.6f;

// Volume levels (0.0f to 1.0f). Hurt sounds sit below the rest.
inline const float FIGHT_HURT_VOLUME     = 0.35f;
inline const float FIGHT_DEATH_VOLUME   = 1.0f;
inline const float FIGHT_VICTORY_VOLUME = 1.0f;

struct FightAudioState {
    float prev_health[2] = {-1.0f, -1.0f};   // -1 = not synced yet
    float gap = 0.0f;
    bool  victory_done = false;
};
inline FightAudioState fight_audio_state;

// Call once after InitWindow(), next to special_audio_load().
inline void fight_audio_load() {
    if (!IsAudioDeviceReady()) InitAudioDevice();

    const char *names[2] = {"aleks", "thomas"};
    for (int i = 0; i < 2; i++) {
        fight_hurt_sfx[i]     = LoadSound(TextFormat("assets/audio/%s_hurt.wav", names[i]));
        fight_death_sfx[i]   = LoadSound(TextFormat("assets/audio/%s_death.wav", names[i]));
        fight_victory_sfx[i] = LoadSound(TextFormat("assets/audio/%s_victory.wav", names[i]));

        SetSoundVolume(fight_hurt_sfx[i],     FIGHT_HURT_VOLUME);
        SetSoundVolume(fight_death_sfx[i],   FIGHT_DEATH_VOLUME);
        SetSoundVolume(fight_victory_sfx[i], FIGHT_VICTORY_VOLUME);

        // DEBUG: a frame count of 0 means that file failed to load
        TraceLog(LOG_INFO, "FIGHT AUDIO [%s]: hurt=%u death=%u victory=%u frames",
                 names[i],
                 fight_hurt_sfx[i].frameCount,
                 fight_death_sfx[i].frameCount,
                 fight_victory_sfx[i].frameCount);
    }
}

// Call once before CloseAudioDevice() / CloseWindow().
inline void fight_audio_unload() {
    for (int i = 0; i < 2; i++) {
        UnloadSound(fight_hurt_sfx[i]);
        UnloadSound(fight_death_sfx[i]);
        UnloadSound(fight_victory_sfx[i]);
    }
}
inline void fight_stop(Sound &s) { if (s.frameCount > 0) StopSound(s); }

// Call when a match starts or restarts: clears state and cuts off leftover sounds.
inline void fight_audio_reset() {
    for (int i = 0; i < 2; i++) {
        fight_stop(fight_hurt_sfx[i]);
        fight_stop(fight_death_sfx[i]);
        fight_stop(fight_victory_sfx[i]);
    }
    fight_audio_state = FightAudioState{};
}

// Call every frame right after hits are applied. A drop in health means that
// fighter was hit. A drop to 0 plays the death sound instead of the hurt sound.
inline void fight_audio_check_health(float h0, float h1) {
    float h[2] = {h0, h1};
    for (int i = 0; i < 2; i++) {
        float prev = fight_audio_state.prev_health[i];
        if (prev >= 0.0f && h[i] < prev) {
            // DEBUG: prints every time a fighter loses health
            TraceLog(LOG_INFO, "FIGHT AUDIO: fighter %d health %.1f -> %.1f", i, prev, h[i]);
            if (h[i] <= 0.0f) PlaySound(fight_death_sfx[i]);
            else              PlaySound(fight_hurt_sfx[i]);
        }
        fight_audio_state.prev_health[i] = h[i];
    }
}

// Call every frame at the TOP of Update(), before the Finished() early return.
// Plays the winner's victory sound once, after any death sound has finished
// plus a short gap. If time ran out with no KO, it plays after the gap alone.
inline void fight_audio_update(float dt, bool finished, float h0, float h1) {
    FightAudioState &s = fight_audio_state;
    if (!finished || s.victory_done) return;

    if (IsSoundPlaying(fight_death_sfx[0]) || IsSoundPlaying(fight_death_sfx[1])) {
        s.gap = 0.0f;       // still dying, keep waiting
        return;
    }

    s.gap += dt;
    if (s.gap < FIGHT_VICTORY_GAP) return;

    s.victory_done = true;
    if (h0 > h1)      PlaySound(fight_victory_sfx[0]);
    else if (h1 > h0) PlaySound(fight_victory_sfx[1]);   // a draw plays nothing
}

#endif