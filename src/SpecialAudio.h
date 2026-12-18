#ifndef SPECIAL_AUDIO_H
#define SPECIAL_AUDIO_H

#include "raylib.h"

inline Sound thomas_special1_sfx;
inline Sound thomas_special2_sfx;
inline Sound aleks_special1_sfx;
inline Sound aleks_special2_sfx;

// Call once after InitWindow() in main.
inline void special_audio_load() {
    if (!IsAudioDeviceReady()) InitAudioDevice();
    thomas_special1_sfx = LoadSound("assets/audio/ThomasEdited/ThomasSpecial1/thomas_special1.wav");
    thomas_special2_sfx = LoadSound("assets/audio/ThomasEdited/ThomasSpecial2/thomas_special2.wav");
    aleks_special1_sfx  = LoadSound("assets/audio/AleksEdited/AleksSpecial1/aleks_special1.wav");
    aleks_special2_sfx  = LoadSound("assets/audio/AleksEdited/AleksSpecial2/aleks_special2.wav");
}

// Call once before CloseAudioDevice() / CloseWindow().
inline void special_audio_unload() {
    UnloadSound(thomas_special1_sfx);
    UnloadSound(thomas_special2_sfx);
    UnloadSound(aleks_special1_sfx);
    UnloadSound(aleks_special2_sfx);
}

#endif