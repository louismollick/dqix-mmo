#include <globaldefs.h>

struct Struct_ov004_021660f4 {
    char unknown_0_[8];
    int pNext_8_;
};

struct Struct_ov004_021660f4_2 {
    struct Struct_ov004_021660f4* pQuestLists_0_[2];
    int pFirstShownQuest_8_;
    char unknown_c_[0x48 - 0xc];
    short questCounts_48_[2];
    short shownQuestCount_4c_;
};
extern struct Struct_ov004_021660f4_2* gQuestList_ov004_0217101c;
#define CONTEXT_VALUE gQuestList_ov004_0217101c

// USA: ClearShownQuestList_ov004_021660f4
extern "C" ARM void ClearShownQuestList_ov004_021660f4(void) {
    struct Struct_ov004_021660f4* questLists[2];
    short questCounts[2];
    struct Struct_ov004_021660f4_2* questList = CONTEXT_VALUE;
    questLists[0] = questList->pQuestLists_0_[0];
    questLists[1] = questList->pQuestLists_0_[1];
    questCounts[0] = questList->questCounts_48_[0];
    questCounts[1] = questList->questCounts_48_[1];

    short i;
    for (i = 0; i < 2; i++) {
        struct Struct_ov004_021660f4* quest = questLists[i];
        short questCount = questCounts[i];
        short j;
        for (j = 0; j < questCount; j++) {
            quest->pNext_8_ = 0;
            quest = (struct Struct_ov004_021660f4*)((char*)quest + 0xc);
        }
    }
    questList->pFirstShownQuest_8_ = 0;
    questList->shownQuestCount_4c_ = 0;
}
