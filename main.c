#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include "os_interface.h"
#include "g_loop.h"
#include "config.h"
#include "ppu.h"
#include <time.h>

static inline uint64_t ns(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000000ull + ts.tv_nsec;
}

int main (int argc, char **argv)
{
    os_SetWindowFrameBuffer(FRAME_WIDTH, FRAME_HEIGHT);

    os_Init();
    os_WindowSize (FRAME_WIDTH, FRAME_HEIGHT);

    LoopInit();

    uint64_t last_fps_time = ns();
    uint32_t frame_count = 0;
    Initialize_Video_Memory();
    Load_Level_Data();

    while(!sys_dat.win32.quit)
    {
        uint64_t start = ns();

        GameLoop();

        os_UpdateBuffer();
        os_NextEvent();
        os_DrawScreen();

        uint64_t end = ns();

        frame_count++;

        uint64_t elapsed = end - last_fps_time;
        if (elapsed >= 1000000000ull)
        {
            double fps = frame_count * 1e9 / (double)elapsed;
            printf("\rFPS: %.2f", fps);

            frame_count = 0;
            last_fps_time = end;
        }
    }

    return 0;
}