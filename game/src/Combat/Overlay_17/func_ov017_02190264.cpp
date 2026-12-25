#include <globaldefs.h>
#include "GameState/GameState.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_0200f3a4_7 { char unknown_0_[0x568]; short objectIndex_568_; };
struct Struct_ov017_02190264 {
    GameObject unknown_0_;
#if defined(jpn)
    char unknown_13c_[0x0c];
#else
    char unknown1_13c_[0x18];
#endif
    short* pModelMemory_154_;
    char unknown_158_[0x17a];
    unsigned char followOrder_2d2_;
};
struct Struct_ov000_02161e30_4 { char monsterId_0_[2]; unsigned char isQueued_2_; };
struct Struct_ov017_021d622c { int objectIndices_0_[13]; };
struct Struct_ov017_02190264_2 { int unknown_0_[4]; };
struct GameState_02000c9c_12;
struct LocalWireless_0202c1a4;
extern "C" int* func_0202ae18();
extern "C" int func_ov017_021925e0();
extern "C" Struct_0200f3a4_7* func_02053c6c(unsigned char*);
extern "C" void InitPartyMemberData_02082828(Struct_0200f3a4_7*);
extern "C" void func_ov017_021bd3d4(void*, int);
extern "C" Struct_ov000_02161e30_4* GetPartyMemberModelLoadTask_ov017_021a4658(GameResources*, int);
extern "C" void RemoveFromQueue_02046a8c(void*, Struct_ov000_02161e30_4*);
extern "C" void func_ov017_021b33d8(void*);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void* GetPitfallZoneIdAndPosition_020120a0(char*, unsigned int);
extern "C" int IsPerformingGesture_020535c8(signed char*);
extern "C" void StopGesture_020531f0(GameObject*);
extern "C" void func_020545ac(short*);
extern "C" int GetRequestedMovie_020115a8(GameState_02000c9c_12*);
extern "C" void ClearGameObjectByIndex_0200fd48(GameState*, int);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState*, int);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(GameResources*, int, int, int, int);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4*);
extern "C" void OrderPartyFollowers_ov017_02190884(int, Struct_ov017_02190264_2*, int*, int, int, int);
extern "C" void RebuildPartyOrders_ov017_02191234(GameResources*);
#if defined(jpn)
#define data_ov017_021d622c data_ov017_021d667c
#endif
extern Struct_ov017_021d622c data_ov017_021d622c;
static inline int inline_020dc548(int arg0) { return arg0 >= 0 && arg0 <= 3; }

// USA: RemovePartyMember_ov017_02190264
extern "C" ARM void RemovePartyMember_ov017_02190264(GameResources* gameResources, int memberIndex) {
    int isValidIndex = inline_020dc548(memberIndex);
    if (!isValidIndex) return;
    GameState* gameState = GameState::GetInstance();
    int* wireless = func_0202ae18();
    void* eventTask = gameResources->unknown_ptr_array_371c[6];
    if (func_ov017_021925e0()) {
        GameObject* partyMember = gameState->GetPartyMemberByIndex(memberIndex);
        if (partyMember && (partyMember->obj3D_.unknown_0_ & 0x1000)) {
            Struct_0200f3a4_7* memberData = func_02053c6c((unsigned char*)partyMember);
            if (memberData) {
                short savedObjectIndex = memberData->objectIndex_568_;
                InitPartyMemberData_02082828(memberData);
                memberData->objectIndex_568_ = savedObjectIndex;
            }
            func_ov017_021bd3d4(eventTask, (unsigned char)memberIndex);
            return;
        }
    }
    Struct_ov000_02161e30_4* loadTask = GetPartyMemberModelLoadTask_ov017_021a4658(gameResources, memberIndex);
    if (loadTask->isQueued_2_) {
        RemoveFromQueue_02046a8c(gameResources->unknown_ptr_array_36fc[1], loadTask);
        func_ov017_021b33d8(loadTask);
    }
    GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
    if (partyMemberBase) {
        if (IsLocalWirelessOn_0202b7d8(wireless) && (partyMemberBase->obj3D_.unknown_0_ & 0x200)) {
            short* zoneId = (short*)GetPitfallZoneIdAndPosition_020120a0((char*)gameState, memberIndex);
            if (zoneId) *zoneId = 0;
        }
        if (IsPerformingGesture_020535c8((signed char*)partyMemberBase)) StopGesture_020531f0(partyMemberBase);
        strcpy(gameResources->unknown_435c_[memberIndex], (char*)partyMemberBase->baseStats_);
        short* modelMemory = ((Struct_ov017_02190264*)partyMemberBase)->pModelMemory_154_;
        if (modelMemory) func_020545ac(modelMemory);
        if (!GetRequestedMovie_020115a8((GameState_02000c9c_12*)gameState)) {
            Struct_0200f3a4_7* memberData = func_02053c6c((unsigned char*)partyMemberBase);
            if (memberData) InitPartyMemberData_02082828(memberData);
        }
    }
    Struct_ov017_021d622c objectIndices = data_ov017_021d622c;
    objectIndices.objectIndices_0_[0] = memberIndex;
    objectIndices.objectIndices_0_[1] = memberIndex * 12 + 0x13;
    objectIndices.objectIndices_0_[2] = memberIndex * 12 + 0x14;
    objectIndices.objectIndices_0_[3] = memberIndex * 12 + 0x15;
    objectIndices.objectIndices_0_[4] = memberIndex * 12 + 0x16;
    objectIndices.objectIndices_0_[5] = memberIndex * 12 + 0x17;
    objectIndices.objectIndices_0_[6] = memberIndex * 12 + 0x18;
    objectIndices.objectIndices_0_[7] = memberIndex * 12 + 0x19;
    objectIndices.objectIndices_0_[8] = memberIndex * 12 + 0x1a;
    objectIndices.objectIndices_0_[9] = memberIndex * 12 + 0x1b;
    objectIndices.objectIndices_0_[10] = memberIndex * 12 + 0x1c;
    objectIndices.objectIndices_0_[11] = memberIndex * 12 + 0x1d;
    for (int i = 0; objectIndices.objectIndices_0_[i] >= 0; i++) ClearGameObjectByIndex_0200fd48(gameState, objectIndices.objectIndices_0_[i]);
    int companionIndex;
    GameState* companionGameState = GameState::GetInstance();
    Struct_ov017_02190264* companionsByOrder[4] = {};
    for (companionIndex = 1; companionIndex < 4; companionIndex++) {
        Struct_ov017_02190264* companion = (Struct_ov017_02190264*)GetCompanionByIndex_0200ff58(companionGameState, companionIndex);
        if (companion) companionsByOrder[companion->followOrder_2d2_] = companion;
    }
    int i;
    Struct_ov017_02190264** companionSlot = companionsByOrder;
    int nextFollowOrder = 1;
    for (i = 0; i < 4; i++) { Struct_ov017_02190264* companion = *companionSlot; if (companion) companion->followOrder_2d2_ = nextFollowOrder++; companionSlot++; }
    if (!IsLocalWirelessOn_0202b7d8(wireless)) {
        RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        return;
    }
    for (int i = 0; i < 4; i++) {
        if (i == GetOwnProtagonistObjectIndex_0202c1a4((LocalWireless_0202c1a4*)wireless)) RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        else {
            Struct_ov017_02190264_2 partyOrder;
            int partyCount = 0;
            OrderPartyFollowers_ov017_02190884(i, &partyOrder, &partyCount, 1, 1, 1);
        }
    }
    RebuildPartyOrders_ov017_02191234(gameResources);
}
