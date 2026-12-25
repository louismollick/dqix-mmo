#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct TextWindowManager_0205d6a0;
extern "C" void CloseTextWindows_0205d6a0(TextWindowManager_0205d6a0*, int);
struct Struct_ov002_021682c0;
struct SafeAllocator;
extern "C" void CreateSkillEntriesPanelAllocators_ov013_02186e74(Struct_ov002_021682c0*, SafeAllocator*);
extern "C" int GetMemberListEntry_ov002_021574d4(void*, int);
extern "C" void SaveMenuCursors_ov002_0215a878(char*);
extern "C" void ResetFieldMenuItemSortList_ov002_0215b428(unsigned char*);
#if defined(jpn)
#define RG(usa, jpn) (jpn)
#else
#define RG(usa, jpn) (usa)
#endif
extern "C" void InitSkillEntriesPanel_ov013_02186eec(void*, int);

// USA: InitSkillPointAllocation_ov002_021682c0
extern "C" ARM void InitSkillPointAllocation_ov002_021682c0(char* menu) {
    *(unsigned int*)(menu + RG(0x247c, 0x22ac)) &= ~0x4;
    SaveMenuCursors_ov002_0215a878(menu);
    CloseTextWindows_0205d6a0((TextWindowManager_0205d6a0*)(menu + RG(0xec8, 0xe20)), 1);
    *(unsigned char*)(menu + RG(0x2454, 0x2288)) = 0;
    *(unsigned char*)(menu + RG(0x2455, 0x2289)) = 0;
#if !defined(jpn)
    ResetFieldMenuItemSortList_ov002_0215b428((unsigned char*)menu);
#endif
    ((SafeAllocator*)(menu + RG(0x850, 0x7b4)))->Reset();
    InitSkillEntriesPanel_ov013_02186eec(menu + RG(0x1d04, 0x1bc8), 1);
    CreateSkillEntriesPanelAllocators_ov013_02186e74((Struct_ov002_021682c0*)(menu + RG(0x1d04, 0x1bc8)), (SafeAllocator*)(menu + RG(0x850, 0x7b4)));
    *(unsigned char*)(menu + RG(0x1d6b, 0x1c1b)) = GetMemberListEntry_ov002_021574d4(menu, *(short*)(menu + RG(0x1c08, 0x1ad0)));
    (*(int*)(menu + RG(0x1bc0, 0x1a88)))++;
}
