#include "g_loop.h"
#include "config.h"
#include "os_interface.h"

Loop_Data loop_dat = {0};

void GameLoop (void)
{
    loop_dat.loops = 0;
    while (GetTickCount() > loop_dat.next_game_tick && loop_dat.loops < loop_dat.max_frameskip)
    {
        loop_dat.next_game_tick += loop_dat.skip_ticks;
        ++loop_dat.loops;
        if (loop_dat.tick < 60) ++loop_dat.tick; else loop_dat.tick = 0;
    }
}

void LoopInit (void)
{
    loop_dat.ticks_per_second = TICKSPERSEC;
    loop_dat.skip_ticks = SKIPTICKS / TICKSPERSEC;
    loop_dat.max_frameskip = FRAMESKIP;
    loop_dat.tick = 0;
    loop_dat.next_game_tick = GetTickCount();
}