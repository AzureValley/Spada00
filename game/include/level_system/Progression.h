#pragma once
#include "level_system/level_system.h"

enum level_State
{
    START,
    PAUSE,PAUSE_SETUP,
    TANSITION_TO_SPAWNING,
    SPAWNING,SPAWNING_SETUP,
    BOSFIGHT,BOSFIGHT_SETUP
};

struct Progression
{
    unsigned int dificulty_level,current_progress,next_level_progress;
    unsigned int current_pause_progress,pause;

    level_State *current_state;
    
    void Init(level_State * current_state);
    void Increase(int amount);
    void Reset();
    void Set_Next_Pause(int new_pause);
};
