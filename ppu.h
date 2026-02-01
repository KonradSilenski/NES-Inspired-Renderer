#ifndef __PPU__
#define __PPU__

#include <stdint.h>
#include <stdbool.h>


typedef struct {
    struct {
        uint8_t attribute_table[15][20];
        uint8_t nametable[30][40];
    } nametable;
    uint8_t frame_palette[8][4];
    uint16_t pattern_table[16][32];
    uint32_t palette[64];
}PPU;

extern const uint32_t colours [64];
extern PPU *ppu;

bool Initialize_Video_Memory(void);
void Load_Level_Data(void);
void Generate_Frame(uint32_t *pixels);

#endif