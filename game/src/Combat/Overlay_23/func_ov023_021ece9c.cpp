#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: UpdateAccoladeSweep_ov023_021ece9c
extern "C" ARM void UpdateAccoladeSweep_ov023_021ece9c(char* display) {
    unsigned short flags = *(unsigned short*)(display + 0x438);
    if (!(flags & 0x80)) return;

    unsigned char sweepState = *(unsigned char*)(display + 0x433);
    if (sweepState == 0) {
        *(short*)(display + 0x448) = (short)~0x23;
        *(unsigned char*)(display + 0x43c) = 0;
        *(unsigned char*)(display + 0x433) = *(unsigned char*)(display + 0x433) + 1;
    }
    if (sweepState != 1) return;

    *(unsigned short*)(display + 0x438) = *(unsigned short*)(display + 0x438) | 1;

    GameState* gameState = GameState::GetInstance();
    unsigned int tickCount = gameState->GetTickCount();
    int counter = *(unsigned char*)(display + 0x43c) + tickCount;
    *(unsigned char*)(display + 0x43c) = (unsigned char)counter;

    float counterValue = (float)(unsigned int)(counter & 0xff);
    float progress = counterValue / 60.0f;
    float distance = progress * 292.0f;
    int sweepOffset = (int)distance;
    *(short*)(display + 0x448) = (short)(sweepOffset - 0x24);

    if (*(short*)(display + 0x448) > 0x100) {
        unsigned short newFlags = *(unsigned short*)(display + 0x438);
        newFlags &= ~0x80;
        *(unsigned short*)(display + 0x438) = newFlags;
        *(short*)(display + 0x448) = (short)~0x23;
        *(unsigned char*)(display + 0x43c) = 0;
        *(unsigned short*)(display + 0x438) = *(unsigned short*)(display + 0x438) | 2;
        *(unsigned char*)(display + 0x433) = 0;
    }
}
