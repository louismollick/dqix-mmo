#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

struct Struct_0205d67c;
extern "C" int GetOpenTextWindowCount_0205d67c(struct Struct_0205d67c*);

// USA: SetResultPanelExperienceGains_ov023_021d8ddc
extern "C" ARM void SetResultPanelExperienceGains_ov023_021d8ddc(void* resultPanel, int* experienceGains) {
    GameState::GetInstance();
    unsigned char* partyOrder = (unsigned char*)resultPanel + 0x124;
    unsigned char partyOrderCount = *((unsigned char*)resultPanel + 0x128);
    memset((char*)resultPanel + 0xdc, 0, 0x10);
    for (int i = 0; i < partyOrderCount; i++) {
        *(int*)((char*)resultPanel + 0xdc + i * 4) = experienceGains[partyOrder[i]];
    }
    int openWindowCount = GetOpenTextWindowCount_0205d67c((struct Struct_0205d67c*)((char*)resultPanel + 0x20));
    if (openWindowCount == 0) {
        *((unsigned char*)resultPanel + 0x11c) = 0;
    } else {
        *((unsigned char*)resultPanel + 0x11c) = 1;
    }
    *((unsigned char*)resultPanel + 0x11a) = 1;
}
