#include <globaldefs.h>

#if defined(jpn)
enum { Enum_02010604_2428 = 0x71c, Enum_02010604_396 = 0x180, Enum_02010604_2432 = 0x720, Enum_02010604_2416 = 0x710, Enum_02010604_3248 = 0xa50, Enum_02010604_3252 = 0xa54, Enum_02010604_3256 = 0xa58, Enum_02010604_1833 = 0x4c9 };
#else
enum { Enum_02010604_2428 = 0x97c, Enum_02010604_396 = 0x18c, Enum_02010604_2432 = 0x980, Enum_02010604_2416 = 0x970, Enum_02010604_3248 = 0xcb0, Enum_02010604_3252 = 0xcb4, Enum_02010604_3256 = 0xcb8, Enum_02010604_1833 = 0x729 };
#endif

#include "GameState/GameState.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif



extern "C" void* func_0202ae18(void);
extern "C" void* func_0205ec34(void);
extern "C" void func_ov017_021d2400(void);
extern "C" void RevivePartyMember_02048150(void* gameObject, int hp, int isPartyOrderRebuildAllowed);
extern "C" void func_ov017_021cedf4(int arg0, int arg1, int arg2);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" void SendPartyToReturnZone_ov017_0219bfb4(int visitType, int zoneId);

extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);

struct Struct_02010604_3;
extern "C" int RestoreFullMP_020482bc(struct Struct_02010604_3* member);

struct Struct_02010604;
extern "C" int SetMotion_02033b88(struct Struct_02010604* object, int motion);

extern "C" void SetFlag_0206df6c(void* flagManager, unsigned char* flags, int flagIndex, int isSet);

extern int data_020f83d8;

struct Struct_02010604_2 {
    char unknown_0_[0x130];
    unsigned int* pStatus_130_;
    char unknown_134_[Enum_02010604_396 - 0x134];
    unsigned int memberFlags_18c_;
};

// USA: ReviveDeadPartyAtReturnZone_02010604
extern "C" ARM void ReviveDeadPartyAtReturnZone_02010604(GameState* gameState, int isFromBattle, int isGoldHalved, int zoneId) {
    void* wireless = func_0202ae18();
    int i;

    if (isFromBattle != 0) {
        if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
            func_ov017_021d2400();
        }
    }

    for (i = 0; i < *((unsigned char*)((char*)gameState + 0x3000) + Enum_02010604_2432); i++) {
        int memberIndex = *((unsigned char*)((char*)gameState + i + 0x3000) + Enum_02010604_2428);
        GameObject* member = gameState->GetPartyMemberByIndex(memberIndex);
        struct Struct_02010604_2* memberView;
        if (member == NULL) continue;
        memberView = (struct Struct_02010604_2*)member;
        if ((*memberView->pStatus_130_ & 1) == 0) continue;
        RevivePartyMember_02048150(member, 0, 1);
        RestoreFullMP_020482bc((struct Struct_02010604_3*)member);
        memberView->memberFlags_18c_ &= ~1;
        SetMotion_02033b88((struct Struct_02010604*)member, 0);
        if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
            func_ov017_021cedf4(memberIndex, 1, 0);
            QueuePartyMemberStatusPacket_ov017_021c9e00(memberIndex, 0, 0, 1);
        }
    }

    if (isGoldHalved != 0) {
        unsigned int* gold = (unsigned int*)((char*)gameState + 0x3000 + Enum_02010604_2416);
        *gold = *gold >> 1;
    }

    SendPartyToReturnZone_ov017_0219bfb4(2, zoneId);

    if (*(int*)((char*)gameState + 0x5000 + Enum_02010604_3248) == 0x10 && *(int*)((char*)gameState + 0x5000 + Enum_02010604_3252) == 2 &&
        *(int*)((char*)gameState + 0x5000 + Enum_02010604_3256) == 1) {
        void* flagManager = func_0205ec34();
        SetFlag_0206df6c(flagManager, (unsigned char*)((char*)flagManager + 0x8c), 0x113a, 0);
    }

    *((unsigned char*)&data_020f83d8 + Enum_02010604_1833) = 0;
}
