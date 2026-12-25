#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_02086e9c;
struct Struct_02086e50;
struct Party_02086a04;
struct Struct_02087574;
struct PattyMember_0201099c_16;
struct Struct_020dcd40 { unsigned char unknown_0_[0x30]; };

extern "C" unsigned short* GetZone3D_02012fe4(void* arg0);
extern "C" int func_02086e9c(Struct_02086e9c* arg0);
extern "C" Struct_02086e50* func_02086e50(Struct_02086e50* arg0, int arg1);
extern "C" void* FindPartyMemberDataByIndex_020108f0(void* gameState, int memberIndex);
extern "C" char* FindFreePartyMemberData_02010954(char* gameState);
extern "C" void func_02086380(unsigned char* arg0);
extern "C" void BuildPartyMemberData_02082d6c(void* memberData, void* pattyMember);
extern "C" void CreatePartyMemberObject_ov017_0218f064(void* gameResources, int memberIndex, int kind, int requestModelLoad, int arg4);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" void func_020875c4(Struct_02087574* arg0, int arg1, int arg2);
extern "C" unsigned char GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void SetLeaderObjectIndex_020546a0(void* companion, int leaderObjectIndex);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);
extern "C" void SetFollowerIndex_020546b4(void*, int);
extern "C" unsigned char* func_02053c6c(unsigned char* arg0);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void func_02042764(void* arg0, void* arg1, int arg2);
extern "C" int GetPattyMemberVocation_020865b0(PattyMember_0201099c_16* pattyMember);
extern "C" void SetVocation_02083ca0(unsigned char* memberData, int vocation);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void* gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);
extern "C" void RemovePattyMember_02086a04(Party_02086a04* party, int id);

// USA: AddJoiningPattyMembers_020dcd40
extern "C" ARM int AddJoiningPattyMembers_020dcd40() {
    int addedCount = 0;
    GameResources* gameResources = GetGameResources();
    GameState* gameState = GameState::GetInstance();
    void* party = GetParty_02010828(gameState);
    unsigned short* zone = GetZone3D_02012fe4(party);
    while (true) {
        int pattyMemberId = func_02086e9c((Struct_02086e9c*)party);
        if (pattyMemberId < 0) {
            break;
        }
        Struct_02086e50* pattyMember = func_02086e50((Struct_02086e50*)party, pattyMemberId);
        if (pattyMember == NULL) {
            break;
        }
        int memberIndex = -1;
        for (int i = 3; i >= 0; i--) {
            if (gameState->GetGameObjectByIndex(i) == NULL) {
                memberIndex = i;
                break;
            }
        }
        if (memberIndex < 0) {
            break;
        }
        void* memberData = FindPartyMemberDataByIndex_020108f0(gameState, memberIndex);
        if (memberData == NULL) {
            memberData = FindFreePartyMemberData_02010954((char*)gameState);
        }
        *(short*)((char*)memberData + 0x568) = memberIndex;
        func_02086380((unsigned char*)memberData);
        BuildPartyMemberData_02082d6c(memberData, pattyMember);
        CreatePartyMemberObject_ov017_0218f064(gameResources, memberIndex, 0x1000, 1, 0);
        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, memberIndex);
        if (companion == NULL) {
            break;
        }
        void* currentParty = GetParty_02010828(gameState);
        func_020875c4((Struct_02087574*)currentParty, pattyMemberId, (signed char)memberIndex);
        companion->obj3D_.SetField06(*zone);
        gameState->GetProtagonist();
        unsigned char leaderObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
        SetLeaderObjectIndex_020546a0(companion, leaderObjectIndex);
        int followerIndex = 0;
        for (int i = 0; i < 4; i++) {
            GameObject* otherCompanion = GetCompanionByIndex_0200ff58(gameState, i);
            if (otherCompanion != NULL && i != memberIndex && leaderObjectIndex == GetLeaderObjectIndex_020546a8(otherCompanion)) {
                followerIndex++;
            }
        }
        SetFollowerIndex_020546b4(companion, followerIndex);
        GetParty_02010828(gameState);
        unsigned char* companionData = func_02053c6c((unsigned char*)companion);
#if defined(jpn)
        strcpy((char*)companion->baseStats_, (const char*)pattyMember + 0x140);
#else
        Struct_020dcd40 nameText;
        __clear(&nameText, 0x30);
        func_02042764((char*)pattyMember + 0x140, &nameText, 1);
        strcpy((char*)companion->baseStats_, (const char*)&nameText);
#endif
        int vocation = GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember);
        unsigned char* vocationLevelBase = (unsigned char*)pattyMember + GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember);
        *(unsigned short*)(companionData + vocation * 2 + 0x16c) = vocationLevelBase[2];
        SetVocation_02083ca0(companionData, GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember));
        RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        RemovePattyMember_02086a04((Party_02086a04*)currentParty, pattyMemberId);
        addedCount++;
    }
    return addedCount;
}
