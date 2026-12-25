#if defined(jpn)
#define R(j,u) (j)
#define func_ov006_02155480 func_ov006_02156b68
#define data_ov011_021889a0 data_ov011_02189700
#define data_ov013_02187dd8 data_ov013_02188cf0
#define func_ov006_02154fe4 func_ov006_02156730
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" void* GetMessageWindow_020421a0();
extern "C" void DrawMessageGlyphs_0204359c(void*, int);
extern "C" void UpdateMessageWindowGraphics_020439b0(void*, int);
struct TextWindowManager_0205d2bc;
extern "C" void CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc(TextWindowManager_0205d2bc*);
extern "C" void func_0205cb60(void*);

// USA: CopySkillPointAllocationWindowsToVRAM_ov013_02184aec
extern "C" ARM void CopySkillPointAllocationWindowsToVRAM_ov013_02184aec(void* allocationWindows) {
    unsigned char* allocationWindowsBytes = (unsigned char*)allocationWindows;
    unsigned char state = allocationWindowsBytes[R(0x5c8,0x63c)];
    switch (state) {
        case 0: case 5: case 6: return;
    }

    void* gameState = GameState::GetInstance();
    void* messageWindow = GetMessageWindow_020421a0();
    int tickCount = ((GameState*)gameState)->GetTickCount();
    DrawMessageGlyphs_0204359c(messageWindow, tickCount);
    UpdateMessageWindowGraphics_020439b0(messageWindow, 0);
    CopyTextWindowManagerBGScreenDataToVRAM_0205d2bc((TextWindowManager_0205d2bc*)(allocationWindowsBytes + R(0x34,0x38)));
    func_0205cb60(allocationWindowsBytes + R(0x3d0,0x3d4));
}
