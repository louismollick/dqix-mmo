#if defined(jpn)
#define R(j,u) (j)
#define func_ov024_021f6f10 func_ov024_021f5c80
#define data_ov023_021ff5b4 data_ov023_021fe83c
#define func_ov023_021fc518 func_ov023_021fb810
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" unsigned char GetGameMode_0200fb9c(char* gameState);
extern "C" unsigned char IsTitleIdleTimeoutEnabled_02012034(void* gameState);
extern "C" int _s32_div_f(int arg0, int arg1);
extern "C" int func_ov017_021d4df8(void* arg0, int arg1);
extern "C" void StartScriptEntry_ov017_021d4ce4(void* scriptVM, int entryId);
extern "C" void ResumeScript_ov017_021d4ccc(void* scriptVM);

// USA: RunMenuScript_ov011_021848a8
extern "C" ARM void RunMenuScript_ov011_021848a8(void* menu) {
    GameState* gameState = GameState::GetInstance();
    if (GetGameMode_0200fb9c((char*)gameState) == 6) {
        if (IsTitleIdleTimeoutEnabled_02012034(gameState) == 1) {
            unsigned int idleTicks = *(unsigned int*)((char*)menu + 0x1d0) + gameState->GetTickCount();
            *(unsigned int*)((char*)menu + 0x1d0) = idleTicks;
            if (idleTicks > 0xe10) {
                *(unsigned int*)((char*)menu + 0x1d0) = 0;
                *(int*)((char*)menu + 0x10c) = 999;
                unsigned char* var2 = (unsigned char*)gameState + R(0x7c9d, 0x7f71);
                unsigned char nextTitleBackgroundIndex = *var2 + 1;
                *var2 = nextTitleBackgroundIndex % 3;
            }
        } else {
            *(unsigned int*)((char*)menu + 0x1d0) = 0;
        }
    }

    if (*(int*)((char*)menu + 0x10c) >= 0) {
        if (func_ov017_021d4df8((char*)menu + 0xb8, *(int*)((char*)menu + 0x10c)) == 0) {
            *(int*)((char*)menu + 0x10c) = -1;
            return;
        }
        *(int*)((char*)menu + 0x110) = *(int*)((char*)menu + 0x10c);
        *(int*)((char*)menu + 0x10c) = -1;
        StartScriptEntry_ov017_021d4ce4((char*)menu + 0xb8, *(int*)((char*)menu + 0x110));
        if (*(int*)((char*)menu + 0xf4) != 0) {
            *(int*)((char*)menu + 0x110) = -1;
        }
        return;
    }

    if (*(int*)((char*)menu + 0x110) < 0) {
        return;
    }
    ResumeScript_ov017_021d4ccc((char*)menu + 0xb8);
    if (*(int*)((char*)menu + 0xf4) != 0) {
        *(int*)((char*)menu + 0x110) = -1;
    }
}
