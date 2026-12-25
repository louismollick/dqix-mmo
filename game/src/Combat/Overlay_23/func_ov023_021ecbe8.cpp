#include <globaldefs.h>
#include "GameState/GameState.h"

// USA: UpdateAccoladeBanner_ov023_021ecbe8
extern "C" ARM void UpdateAccoladeBanner_ov023_021ecbe8(char* arg0) {
#if defined(jpn)
    enum { Enum_ov023_021ecbe8_580 = 0x15c };
#else
    enum { Enum_ov023_021ecbe8_580 = 0x244 };
#endif
    if (!(*(unsigned short*)(arg0 + 0x438) & 0x40)) return;

    unsigned char bannerState = *(unsigned char*)(arg0 + 0x433);
    if (bannerState == 0) {
        unsigned char entryIndex = *(unsigned char*)(arg0 + 0x28);
        char* entries = *(char**)(arg0 + 0x20);
        unsigned int plateType = (*(unsigned int*)(entries + entryIndex * Enum_ov023_021ecbe8_580)) >> 30;

        switch (plateType) {
        case 0:
            *(unsigned char*)(arg0 + 0x43d) = 0;
            *(short*)(arg0 + 0x440) = 3;
            *(short*)(arg0 + 0x442) = 3;
            *(short*)(arg0 + 0x444) = 0x1a;
            *(short*)(arg0 + 0x446) = 7;
            break;
        case 1:
            *(unsigned char*)(arg0 + 0x43d) = 1;
            *(short*)(arg0 + 0x440) = 3;
            *(short*)(arg0 + 0x442) = 3;
            *(short*)(arg0 + 0x444) = 0x1a;
            *(short*)(arg0 + 0x446) = 7;
            break;
        case 2:
            *(unsigned char*)(arg0 + 0x43d) = 2;
            *(short*)(arg0 + 0x440) = 0;
            *(short*)(arg0 + 0x442) = 1;
            *(short*)(arg0 + 0x444) = 0x20;
            *(short*)(arg0 + 0x446) = 0xb;
            break;
        }

        *(short*)(arg0 + 0x43a) = 0x60;
        *(short*)(arg0 + 0x43e) = (short)((*(short*)(arg0 + 0x43a) - (*(short*)(arg0 + 0x442) << 3) - 0x41) / 8 + 2);
        if (*(short*)(arg0 + 0x43e) <= 0) *(short*)(arg0 + 0x43e) = 0;
        *(unsigned char*)(arg0 + 0x433) = *(unsigned char*)(arg0 + 0x433) + 1;
    }

    if (bannerState == 1) {
        GameState* gameState = GameState::GetInstance();
        unsigned int tickCount = gameState->GetTickCount();

        int counter = *(unsigned char*)(arg0 + 0x43c) + (int)tickCount;
        *(unsigned char*)(arg0 + 0x43c) = (unsigned char)counter;
        float progress = (float)(unsigned int)(counter & 0xff) / 60.0f;
        float one = 1.0f;
        float slideOffset = (float)*(short*)(arg0 + 0x43a);
        float easeFactor = progress - one;
        float scaledOffset = slideOffset * easeFactor;
        *(short*)(arg0 + 0x43a) = (short)(scaledOffset * (progress - one));

        *(short*)(arg0 + 0x43e) = (short)((*(short*)(arg0 + 0x43a) - (*(short*)(arg0 + 0x442) << 3) - 0x41) / 8 + 2);
        if (*(short*)(arg0 + 0x43e) <= 0) *(short*)(arg0 + 0x43e) = 0;

        if (*(short*)(arg0 + 0x43a) < 1) {
            *(short*)(arg0 + 0x43a) = 0;
            *(unsigned char*)(arg0 + 0x433) = *(unsigned char*)(arg0 + 0x433) + 1;
        }
    }

    if (bannerState != 2) return;

    *(unsigned short*)(arg0 + 0x438) = *(unsigned short*)(arg0 + 0x438) & ~0x40;
    *(unsigned char*)(arg0 + 0x433) = 0;
}
