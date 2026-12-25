#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0x7e8
#define REGION_OFFSET_1 0x7bc
#define REGION_OFFSET_2 0x768
#define REGION_OFFSET_3 0x76c
#define REGION_OFFSET_4 0x778
#define REGION_OFFSET_5 0x7e4
#define REGION_OFFSET_6 0x31c
#define REGION_OFFSET_7 0x3400
#else
#define REGION_OFFSET_0 0x5f8
#define REGION_OFFSET_1 0x5cc
#define REGION_OFFSET_2 0x574
#define REGION_OFFSET_3 0x578
#define REGION_OFFSET_4 0x588
#define REGION_OFFSET_5 0x5f4
#define REGION_OFFSET_6 0x760
#define REGION_OFFSET_7 0x3000
#endif

extern "C" void CopyBattleUIToVRAM_ov000_021742c8(void* battleUI);
extern "C" void UpdateSkillEntriesPanel_ov013_021870c0(void* panel);
struct Struct_ov000_02160ad0;
extern "C" void CopyTextWindowsToVRAM_ov023_021d8c94(struct Struct_ov000_02160ad0* panel);
extern "C" void CopyAccoladeDisplayToVRAM_ov023_021eb4f4(char* display);
extern "C" void CopySkillPointAllocationWindowsToVRAM_ov013_02184aec(void* allocationWindows);

// USA: CopyBattleSceneToVRAM_ov000_02160ad0
extern "C" ARM void CopyBattleSceneToVRAM_ov000_02160ad0(char* battleScene) {
    if (*(int*)(battleScene + 0x5000 + REGION_OFFSET_0) == 0) return;
    if (*(void**)(battleScene + 0x5000 + REGION_OFFSET_1) != 0) {
        CopyAccoladeDisplayToVRAM_ov023_021eb4f4(*(char**)(battleScene + 0x5000 + REGION_OFFSET_1));
    }
    if (*(void**)(battleScene + 0x5000 + REGION_OFFSET_2) != 0) {
        CopySkillPointAllocationWindowsToVRAM_ov013_02184aec(*(void**)(battleScene + 0x5000 + REGION_OFFSET_2));
        if (*(void**)(battleScene + 0x5000 + REGION_OFFSET_3) == 0) return;
        UpdateSkillEntriesPanel_ov013_021870c0(*(void**)(battleScene + 0x5000 + REGION_OFFSET_3));
        return;
    }
    if (*(struct Struct_ov000_02160ad0**)(battleScene + 0x5000 + REGION_OFFSET_4) != 0) {
        CopyTextWindowsToVRAM_ov023_021d8c94(*(struct Struct_ov000_02160ad0**)(battleScene + 0x5000 + REGION_OFFSET_4));
        return;
    }
    if (*(int*)(battleScene + 0x5000 + REGION_OFFSET_5) & 0x40000) return;
    CopyBattleUIToVRAM_ov000_021742c8(battleScene + REGION_OFFSET_6 + REGION_OFFSET_7);
}
