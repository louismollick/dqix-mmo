#include "host.h"
#include <globaldefs.h>
#include "std_library_functions.h"
#include "Graphics/VRAMStaging.h"
#include "Combat/MapDisplay.h"
#include "Resource/GameResources.h"
#include "Graphics/BGLayer.h"

extern char data_02107800;

extern "C" unsigned int GetMainBG1ScreenBase(void);
extern "C" void ColorEffect_ConfigureAlphaBlend(void* reg, int a, int b, int c, int d);

#define BG_UPLOAD_SOURCE_OFFSET 0x280
#define BG_UPLOAD_SIZE 0x900

// USA: InitMessageBGLayers_02044d0c
extern "C" ARM void InitMessageBGLayers_02044d0c(void) {
    volatile unsigned int* displayRegisterWords = (volatile unsigned int*)0x04000000;
    volatile unsigned short* displayRegisterHalfwords = (volatile unsigned short*)0x04000000;

    displayRegisterWords[0] = (displayRegisterWords[0] & ~0x1f00u) | 0x1100u;
    displayRegisterWords[6] = 0;
    displayRegisterWords[7] = 0;
    displayRegisterHalfwords[5] = (displayRegisterHalfwords[5] & 0x43) | 0x1d00;
    displayRegisterHalfwords[6] = (displayRegisterHalfwords[6] & 0x43) | 0x1e00;
    displayRegisterHalfwords[7] = (displayRegisterHalfwords[7] & 0x43) | 0x308 | 0x1c00;

    char* screenBuffer = *(char**)&data_02107800;
    char* fileData = *(char**)((char*)GetGameResources() + 0x2c);

    struct BGLayer_02020cb8 bgLayer;
    ((BGLayer*)(&bgLayer))->Reset();
    bgLayer.isSubScreen_1c_0_ = 0;
    bgLayer.bgIndex_1c_4_ = 3;
    if (fileData) host_canvas_palette(fileData + 12, -2);
    ((BGLayer*)(&bgLayer))->ProcessGraphicsFile((const void*)fileData, (SafeAllocator*)0, 0);

    if (screenBuffer != 0) {
        unsigned char i;
        host_map_row(nullptr, screenBuffer, 0x1000, 0);
        memset(screenBuffer, 0, 0x1000);
        for (i = 0; i < 6; i++) {
            StageMemoryToVRAM(VRAMSubregion_MainBG3Character, screenBuffer, i << 12, 0x1000, 1, 0);
        }
        char* windowTiles = *(char**)(&data_02107800 + 4);
        if (windowTiles + BG_UPLOAD_SOURCE_OFFSET != 0) {
            StageMemoryToVRAM(VRAMSubregion_MainBG2Character, windowTiles + BG_UPLOAD_SOURCE_OFFSET, 0x20, BG_UPLOAD_SIZE, 1, 0);
        }
    }

    if (screenBuffer != 0) {
        unsigned short* screenEntries;
        unsigned short i;
        host_map_row(nullptr, screenBuffer, 0x1000, 0);
        memset(screenBuffer, 0, 0x1000);
        StageMemoryToVRAM(VRAMSubregion_MainBG2Screen, screenBuffer, 0, 0x800, 1, 0);
        screenEntries = (unsigned short*)(screenBuffer + 0x800);
        host_tile_run(screenEntries, 0x300, 0, true);
        for (i = 0; i < 0x300; i++) {
            *screenEntries = i;
            screenEntries++;
        }
        StageMemoryToVRAM(VRAMSubregion_MainBG3Screen, screenBuffer, 0, 0x800, 1, 0);
        unsigned int screenBase = GetMainBG1ScreenBase();
        if (screenBase != 0) {
            memset((void*)screenBase, 0, 0x800);
        }
    }

    ColorEffect_ConfigureAlphaBlend((void*)0x04000050, 4, 1, 0xa, 6);

    volatile unsigned short* bgControlRegisters = (volatile unsigned short*)0x04000008;
    bgControlRegisters[0] = (bgControlRegisters[0] & ~3u) | 3u;
    bgControlRegisters[1] = (bgControlRegisters[1] & ~3u) | 2u;
    bgControlRegisters[2] = (bgControlRegisters[2] & ~3u) | 1u;
    bgControlRegisters[3] = bgControlRegisters[3] & ~3u;
}
