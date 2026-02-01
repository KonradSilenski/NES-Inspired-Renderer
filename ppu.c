#include <string.h>
#include <stdlib.h>
#include "ppu.h"
#include "level1.h"


PPU *ppu;
const uint32_t colours[64] =
    {
        0x656666, 0x002D69, 0x131F7F, 0x3C137C, 0x600B62, 0x730A37, 0x710F07, 0x5A1A00, 0x342800, 0x0B3400, 0x003C00, 0x013D10, 0x013840, 0x000000, 0x000000, 0x000000,
        0xAEAEAE, 0x0F63B3, 0x4051D0, 0x7841CC, 0xA736A9, 0xC03470, 0xBD3C30, 0x9F4A00, 0x6D5C01, 0x366D01, 0x077704, 0x00793D, 0x00727D, 0x000000, 0x000000, 0x000000,
        0xFEFEFF, 0x5DB3FF, 0x8FA1FF, 0xC890FF, 0xF785FA, 0xFF83C0, 0xFF8B7F, 0xEF9A49, 0xBDAC2C, 0x85BC2F, 0x55C753, 0x3CC98C, 0x3EC2CD, 0x4E4E4D, 0x000000, 0x000000,
        0xFEFEFF, 0xBCDFFF, 0xD1D8FF, 0xE8D1FF, 0xFBCDFD, 0xFFCCE5, 0xFFCFCA, 0xF8D5B4, 0xE4DCA8, 0xCCE3A9, 0xB9E8B8, 0xAEE8D0, 0xAFE5EA, 0xB7B6B6, 0x000000, 0x000000
    };

bool Initialize_Video_Memory(void)
{
    ppu = calloc(1, sizeof(PPU));
    if (!ppu) {
        return false;
    } else {
        memcpy(ppu->palette, colours, sizeof(colours));
        return true;
    }
}

void Load_Level_Data(void)
{
    memcpy(ppu->pattern_table, patterns, sizeof(patterns));
    memcpy(ppu->nametable.nametable, layout, sizeof(layout));
    memcpy(ppu->nametable.attribute_table, attributes, sizeof(attributes));
    memcpy(ppu->frame_palette, frame_colours, sizeof(frame_colours));
}

void Generate_Frame(uint32_t *pixels)
{
    for (int i = 0; i < 30; ++i)
    {
        for (int ii = 0; ii < 16; ++ii)
        {
            for (int iii = 0; iii < 40; ++iii)
            {
                uint8_t tile = ppu->nametable.nametable[i][iii];

                uint16_t pattern_data   = ppu->pattern_table[tile][ii];
                uint16_t pattern_colour = ppu->pattern_table[tile][16 + ii];

                uint8_t attribute = ppu->nametable.attribute_table[i/2][iii/2];

                for (int px = 0; px < 16; px++)
                {
                    int bit = 15 - px;

                    uint8_t low  = (pattern_data   >> bit) & 1;
                    uint8_t high = (pattern_colour >> bit) & 1;

                    uint8_t pixel = (high << 1) | low;

                    pixel = ppu->frame_palette[attribute][pixel];

                    int x = iii * 16 + px;
                    int y = i * 16 + ii;

                    pixels[y * 640 + x] = ppu->palette[pixel];
                }
            }
        }
    }
}