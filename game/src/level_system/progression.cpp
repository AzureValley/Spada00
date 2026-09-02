#include "level_system/level_system.h"


//---------------------------------------------------------------------------------------------------------
// Progression
//---------------------------------------------------------------------------------------------------------
void Progression::Init(level_State * current_state)
{
    this->current_state = current_state;

    this->dificulty_level = 0;
    this->current_progress = 0;
    this->next_level_progress = STARTER_REQUIREMENT;

    this->current_pause_progress = 0;
    this->pause = 0;
}

void Progression::Increase(int amount)
{
    this->current_progress += amount;
    if (current_progress >= next_level_progress)
    {
        current_progress = 0;
        next_level_progress += NEXT_LEVEL_INCREASE;
        current_pause_progress++;
        dificulty_level++;
        if (current_pause_progress == pause)
        {
            *current_state = PAUSE_SETUP;
        }
    }
}

void Progression::Reset()
{
    this->dificulty_level = 0;
    this->current_progress = 0;
    this->next_level_progress = STARTER_REQUIREMENT;

    this->current_pause_progress = 0;
    this->pause = 0;
}

void Progression::Set_Next_Pause(int new_pause)
{
    this->pause = new_pause;
    this->current_pause_progress = 0;
}