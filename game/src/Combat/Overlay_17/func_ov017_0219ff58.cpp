#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Main/CopyRecord0200fbb4.h"
#include "Resource/GameResources.h"

struct Struct_02048260_2;
struct Struct_02010604_3;
struct Struct_02010604;
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;

struct Struct_ov017_0219ff58 {
    short zoneId_0_;
    char isZoneChangeRequested_2_;
    char unknown_3_[4];
    char hasPosition_7_;
    char unknown_8_[8];
    int position_10_[3];
    short rotationY_1c_;
    char unknown_1e_[0x70 - 0x1e];
};

struct Struct_ov017_0219ff58_2 {
    unsigned int statusFlags_0_;
};

struct Struct_ov017_0219ff58_3 {
    unsigned char unknown_0_[0x130];
    Struct_ov017_0219ff58_2* pStatus_130_;
#if defined(jpn)
    unsigned char unknown_134_[0x180 - 0x134];
#else
    unsigned char unknown1_134_[0x18c - 0x134];
#endif
    unsigned int memberFlags_18c_;
};

extern "C" int TestRealmOfTheMightyFlags_02011b50(void* gameState, int flagMask);
extern "C" void func_02011b3c(void* arg0, unsigned char arg1);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void RevivePartyMember_02048150(void* gameObject, int hp, int isPartyOrderRebuildAllowed);
extern "C" int RestoreFullHP_02048260(struct Struct_02048260_2* member);
extern "C" int RestoreFullMP_020482bc(struct Struct_02010604_3* member);
extern "C" int SetMotion_02033b88(struct Struct_02010604* object, int motion);
extern "C" void SetFollowedObjectIndex_02039858(unsigned char*, int);
extern "C" void SetFollowLineIndex_0203986c(unsigned char* object, int lineIndex);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" void func_ov017_021cedf4(int arg0, int arg1, int arg2);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);
extern "C" void InitZoneEntry_02070378(char* zoneEntry);
extern "C" void ResetZoneLoadTask_ov017_0219e310(unsigned char* task, int isFullReset);
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

// USA: SendPartyToTemple_ov017_0219ff58
extern "C" ARM int SendPartyToTemple_ov017_0219ff58(unsigned char* gameResources, int isFieldTravel, int isLoadQueued, int isPartyRestored) {
#if defined(jpn)
 enum { Enum_ov017_0219ff58_1804=0x4fc, Enum_ov017_0219ff58_1788=0x4ec };
#else
 enum { Enum_ov017_0219ff58_1804=0x70c, Enum_ov017_0219ff58_1788=0x6fc };
#endif
    GameState* gameState = GameState::GetInstance();
    if (TestRealmOfTheMightyFlags_02011b50(gameState, 1) != 0) {
        if (isPartyRestored != 0) {
            GetGameResources();
            signed char protagonistObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
            Struct_ov017_0219ff58_3* protagonist = (Struct_ov017_0219ff58_3*)gameState->GetPartyMemberByIndex(protagonistObjectIndex);
            if (protagonist != NULL) {
                RevivePartyMember_02048150(protagonist, 0, 1);
                RestoreFullHP_02048260((struct Struct_02048260_2*)protagonist);
                RestoreFullMP_020482bc((struct Struct_02010604_3*)protagonist);
                protagonist->memberFlags_18c_ &= ~1;
                SetMotion_02033b88((struct Struct_02010604*)protagonist, 0);
                if (protagonist->pStatus_130_->statusFlags_0_ & 1) {
                    SetFollowedObjectIndex_02039858((unsigned char*)protagonist, -1);
                    SetFollowLineIndex_0203986c((unsigned char*)protagonist, 0);
                    EnablePlayerControl_020397c0(protagonist);
                }
                func_ov017_021cedf4(protagonistObjectIndex, 1, 0);
                QueuePartyMemberStatusPacket_ov017_021c9e00(protagonistObjectIndex, 0, 0, 1);
            }
            for (signed char i = 0; i < 4; i++) {
                Struct_ov017_0219ff58_3* companion = (Struct_ov017_0219ff58_3*)GetCompanionByIndex_0200ff58(gameState, i);
                if (companion != NULL && protagonistObjectIndex == GetLeaderObjectIndex_020546a8(companion)) {
                    RevivePartyMember_02048150(companion, 0, 1);
                    RestoreFullHP_02048260((struct Struct_02048260_2*)companion);
                    RestoreFullMP_020482bc((struct Struct_02010604_3*)companion);
                    companion->memberFlags_18c_ &= ~1;
                    SetMotion_02033b88((struct Struct_02010604*)companion, 0);
                    func_ov017_021cedf4(i, 1, 0);
                    QueuePartyMemberStatusPacket_ov017_021c9e00(i, 0, 0, 1);
                }
            }
        }

        if (isFieldTravel != 0) func_02011b3c(gameState, 2);
        if (isLoadQueued != 0) func_02011b3c(gameState, 4);
        if (isPartyRestored != 0) func_02011b3c(gameState, 8);

        Struct_ov017_0219ff58 templeZoneEntry;
        InitZoneEntry_02070378((char*)&templeZoneEntry);
        templeZoneEntry.zoneId_0_ = 0x10d0;
        templeZoneEntry.isZoneChangeRequested_2_ = isPartyRestored == 0;
        templeZoneEntry.hasPosition_7_ = 1;
        templeZoneEntry.position_10_[0] = -0xf5;
        templeZoneEntry.position_10_[1] = 0x1199;
        templeZoneEntry.position_10_[2] = -0x30a3;
        templeZoneEntry.rotationY_1c_ = 0x323d;
        func_0200fba4(gameState, &templeZoneEntry);

        if (isLoadQueued != 0) {
            ResetZoneLoadTask_ov017_0219e310(*(unsigned char**)(gameResources + 0x3000 + Enum_ov017_0219ff58_1804), 0);
            AppendToQueue_020469b4(*(struct Queue_0201bdac_2**)(gameResources + 0x3000 + Enum_ov017_0219ff58_1788),
                             *(struct QueueNode_0201bdac**)(gameResources + 0x3000 + Enum_ov017_0219ff58_1804));
        }
        return 1;
    }
    return 0;
}
