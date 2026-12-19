#ifndef MUSIC_MANAGER_H
#define MUSIC_MANAGER_H

#include "raylib.h"

// Music streams from disk, so it uses Music (not Sound) and must be updated every frame.
inline Music level_music;
inline Music boss_music;

enum MusicTrack { MUSIC_NONE, MUSIC_LEVEL, MUSIC_BOSS };
inline MusicTrack current_music = MUSIC_NONE;

// Music volume (0.0f to 1.0f). Keep it below the sound effects so they stay audible.
inline const float LEVEL_MUSIC_VOLUME = 0.1f;
inline const float BOSS_MUSIC_VOLUME  = 0.1f;

// Call once after InitWindow(), next to the other audio loads.
inline void music_load() {
    if (!IsAudioDeviceReady()) InitAudioDevice();

    level_music = LoadMusicStream("assets/audio/level_music.wav");
    boss_music  = LoadMusicStream("assets/audio/boss_music.wav");

    level_music.looping = true;
    boss_music.looping  = true;

    SetMusicVolume(level_music, LEVEL_MUSIC_VOLUME);
    SetMusicVolume(boss_music,  BOSS_MUSIC_VOLUME);

    // DEBUG: a frame count of 0 means that file failed to load
    TraceLog(LOG_INFO, "MUSIC: level=%u boss=%u frames",
             level_music.frameCount, boss_music.frameCount);
}

// Call once before CloseWindow().
inline void music_unload() {
    if (level_music.frameCount > 0) { StopMusicStream(level_music); UnloadMusicStream(level_music); }
    if (boss_music.frameCount  > 0) { StopMusicStream(boss_music);  UnloadMusicStream(boss_music); }
    current_music = MUSIC_NONE;
}

// Switches to the requested track. Does nothing if it is already playing.
// MUSIC_NONE stops whatever is playing. A track restarts from the beginning
// the next time it is selected.
inline void music_set(MusicTrack track) {
    if (track == current_music) return;

    if (current_music == MUSIC_LEVEL && level_music.frameCount > 0) StopMusicStream(level_music);
    if (current_music == MUSIC_BOSS  && boss_music.frameCount  > 0) StopMusicStream(boss_music);

    current_music = track;

    if (track == MUSIC_LEVEL && level_music.frameCount > 0) PlayMusicStream(level_music);
    if (track == MUSIC_BOSS  && boss_music.frameCount  > 0) PlayMusicStream(boss_music);
}

// Call every frame. Streams keep playing only while this feeds them.
inline void music_update() {
    if (current_music == MUSIC_LEVEL && level_music.frameCount > 0) UpdateMusicStream(level_music);
    if (current_music == MUSIC_BOSS  && boss_music.frameCount  > 0) UpdateMusicStream(boss_music);
}

#endif