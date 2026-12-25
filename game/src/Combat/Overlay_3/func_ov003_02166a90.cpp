#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_020d6c00 func_020d8608
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif



struct PattyMember_0201099c_16;
struct Struct_02033834;
struct GlobalFlags_02038598_4;
struct QueueNode_02015438;
struct PartyMemberData_02082d6c;
struct PattyMember_02082d6c_2;
struct Struct_ov003_02166a90_5 {
#if defined(jpn)
    unsigned char unknown_0_[0x2ca];
    signed char memberIndex_4a2_;
    unsigned char unknown_2cb_[0x2e4 - 0x2cb];
#else
    unsigned char unknown1_0_[0x4a2];
    signed char memberIndex_4a2_;
    unsigned char unknown_4a3_[0x4bc - 0x4a3];
#endif
    unsigned char step_4bc_;
};
struct Struct_ov003_02166a90_6 {
    unsigned char unknown_0_[2];
    unsigned char levels_2_[13];
    unsigned char unknown_f_[0x13f - 0xf];
    unsigned char presetIndex_13f_0_ : 3;
    unsigned char unknown_13f_3_ : 5;
    unsigned char name_140_[0x34];
};
struct Struct_ov003_02166a90_7 {
    unsigned char unknown_0_[0x568];
    short objectIndex_568_;
};
struct Struct_ov003_02166a90 {
    Object3D unknown_0_;
    unsigned char unknown_ac_[0x134 - 0xac];
    char* pName_134_;
};
struct Struct_ov003_02166a90_2 {
    unsigned char unknown_0_[0x16c];
    unsigned short levels_16c_[16];
};
struct Struct_ov003_02166a90_3 {
    unsigned char unknown_0_[0xb];
    unsigned char loadFlags_b_;
};
struct Struct_ov003_02166a90_4 {
    unsigned char unknown_0_[0x8c];
    unsigned char flags_8c_[1];
};
extern Vector3i gPartyMemberSpawnPositions_ov003_0217f4b8[3];

extern "C" Struct_ov003_02166a90_6* FindPattyMemberById_ov003_02160bf8(Struct_ov003_02166a90_5*, int);
extern "C" int GetResources_0200fb8c(int*);
extern "C" void* GetZone3D_02012fe4(void);
extern "C" void* FindPartyMemberDataByIndex_020108f0(void*, int);
extern "C" void* FindFreePartyMemberData_02010954(char*);
extern "C" void func_02086380(unsigned char*);
extern "C" void BuildPartyMemberData_02082d6c(PartyMemberData_02082d6c*, PattyMember_02082d6c_2*);
extern "C" void CreatePartyMemberObject_ov017_0218f064(GameResources*, int, int, int, int);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState*, int);
extern "C" void SetFacingInstantly_02033874(Struct_02033834*, int);
extern "C" unsigned char* GetPartyMemberModelLoadTask_ov017_021a4658(unsigned char*, int);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void SetLeaderObjectIndex_020546a0(void*, int);
extern "C" int GetLeaderObjectIndex_020546a8(void*);
extern "C" void SetFollowerIndex_020546b4(void*, int);
typedef void (*Type_ov003_02166a90)(void*, int);
extern "C" int func_02053c6c(unsigned char*);
extern "C" void func_02042764(unsigned char*, char*, int);
extern "C" int GetPattyMemberVocation_020865b0(PattyMember_0201099c_16*);
extern "C" void SetVocation_02083ca0(unsigned char*, int);
extern "C" void* func_020d6c00(void);
extern "C" void SetGlobalFlags_020466e4(unsigned int*, unsigned int);
extern "C" int GetQueueHeadType_02046b24(QueueNode_02015438**);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int*);
extern "C" void func_ov017_021cc340(int, int, int);
extern "C" void QueuePartyMemberSeedBonusesPacket_ov017_021cf078(int, unsigned short, unsigned char);
extern "C" void func_ov017_021cc97c(int);
extern "C" void func_ov017_021cca5c(int, int);
extern "C" void func_ov017_021ccb58(int, int);
extern "C" void* func_0205ec34(void);
extern "C" void RecordEquippedWardrobeItems_0206e424(void*, int);
extern "C" void SetFlag_0206df6c(void*, unsigned char*, int, int);
extern "C" void ClearGlobalFlags_020466f4(GlobalFlags_02038598_4*, unsigned int);
extern "C" void RebuildPartyOrders_ov017_02191234(unsigned char*);
extern "C" void RestartMapDisplay_020dc2d0(int);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void*, int, int, int, int);
extern "C" void LoadPartyMemberColors_020dc7e8(int, int);
extern "C" void func_ov017_021d0dbc(void);
extern "C" void SendObjectPosition_ov017_021cee78(int, unsigned char);

// USA: UpdateJoinPattyMember_ov003_02166a90
extern "C" ARM int UpdateJoinPattyMember_ov003_02166a90(Struct_ov003_02166a90_5* menu, int id) {
    Struct_ov003_02166a90_6* pattyMember = FindPattyMemberById_ov003_02160bf8(menu, id);
    if (pattyMember == 0) {
        return 0;
    }
    int isInnStaff = 0;
    if (pattyMember->presetIndex_13f_0_ == 2 || pattyMember->presetIndex_13f_0_ == 3 || pattyMember->presetIndex_13f_0_ == 4) {
        isInnStaff = 1;
    }
    GameState* gameState = GameState::GetInstance();
    GameResources* gameResources = (GameResources*)GetResources_0200fb8c((int*)gameState);
    unsigned short* zone = (unsigned short*)GetZone3D_02012fe4();
    if (menu->step_4bc_ == 0) {
        int freeIndex = -1;
        for (int i = 3; i >= 0; i--) {
            if (gameState->GetGameObjectByIndex(i) == 0) {
                freeIndex = i;
                break;
            }
        }
        if (freeIndex >= 0) {
            menu->memberIndex_4a2_ = freeIndex;
            SetSubBrightness(gameResources, -16, 20);
            menu->step_4bc_++;
        } else {
            menu->step_4bc_ = 0;
            return -1;
        }
    }
    if (menu->step_4bc_ == 1) {
        if (IsSubBrightnessTransitionActive(gameResources) != 0) {
            return 0;
        }
        Struct_ov003_02166a90_7* memberData = (Struct_ov003_02166a90_7*)FindPartyMemberDataByIndex_020108f0(gameState, menu->memberIndex_4a2_);
        if (memberData == 0) {
            memberData = (Struct_ov003_02166a90_7*)FindFreePartyMemberData_02010954((char*)gameState);
        }
        memberData->objectIndex_568_ = menu->memberIndex_4a2_;
        func_02086380((unsigned char*)memberData);
        BuildPartyMemberData_02082d6c((PartyMemberData_02082d6c*)memberData, (PattyMember_02082d6c_2*)pattyMember);
        CreatePartyMemberObject_ov017_0218f064(gameResources, menu->memberIndex_4a2_, 0x1000, 1, 0);
        GameObject* companion = GetCompanionByIndex_0200ff58(gameState, menu->memberIndex_4a2_);
        if (companion == 0) {
            return 0;
        }
        companion->obj3D_.SetField06(*zone);
        gameState->GetProtagonist();
        companion->obj3D_.position_ = gPartyMemberSpawnPositions_ov003_0217f4b8[menu->memberIndex_4a2_ - 1];
        SetFacingInstantly_02033874((Struct_02033834*)companion, 0x323d);
        Struct_ov003_02166a90_3* modelLoadTask = (Struct_ov003_02166a90_3*)GetPartyMemberModelLoadTask_ov017_021a4658((unsigned char*)gameResources, menu->memberIndex_4a2_);
        if (isInnStaff == 0) {
            modelLoadTask->loadFlags_b_ |= 8;
        }
        int leaderObjectIndex = GetProtagonistObjectIndex_020100a8(gameState);
        ((Type_ov003_02166a90)SetLeaderObjectIndex_020546a0)(companion, leaderObjectIndex);
        int followerIndex = 0;
        for (int i = 0; i < 4; i++) {
            GameObject* otherCompanion = GetCompanionByIndex_0200ff58(gameState, i);
            if (otherCompanion != 0 && i != menu->memberIndex_4a2_) {
                if (leaderObjectIndex == GetLeaderObjectIndex_020546a8(otherCompanion)) {
                    followerIndex++;
                }
            }
        }
        ((Type_ov003_02166a90)SetFollowerIndex_020546b4)(companion, followerIndex);
        GetParty_02010828(gameState);
        Struct_ov003_02166a90_2* attachedMemberData = (Struct_ov003_02166a90_2*)func_02053c6c((unsigned char*)companion);
#if defined(jpn)
        strcpy(((Struct_ov003_02166a90*)companion)->pName_134_, (char*)pattyMember->name_140_);
#else
        char nameText[0x30] = {0};
        func_02042764(pattyMember->name_140_, nameText, 1);
        strcpy(((Struct_ov003_02166a90*)companion)->pName_134_, nameText);
#endif
        int vocation = GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember);
        attachedMemberData->levels_16c_[vocation] = pattyMember->levels_2_[GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember)];
        SetVocation_02083ca0((unsigned char*)attachedMemberData, GetPattyMemberVocation_020865b0((PattyMember_0201099c_16*)pattyMember));
        menu->step_4bc_++;
    }
    if (menu->step_4bc_ == 2) {
        QueueNode_02015438** queue = (QueueNode_02015438**)gameResources->unknown_ptr_array_36fc[1];
        SetGlobalFlags_020466e4((unsigned int*)func_020d6c00(), 0x41);
        if (GetQueueHeadType_02046b24(queue) != 0x13) {
            menu->step_4bc_++;
        }
    }
    if (menu->step_4bc_ == 3) {
        if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18()) != 0) {
            func_ov017_021cc340(menu->memberIndex_4a2_, 1, -1);
            for (int i = 0; i < 13; i++) {
                QueuePartyMemberSeedBonusesPacket_ov017_021cf078(menu->memberIndex_4a2_, (unsigned char)i, 0);
            }
            func_ov017_021cc97c(menu->memberIndex_4a2_);
            func_ov017_021cca5c(menu->memberIndex_4a2_, 0);
            func_ov017_021cca5c(menu->memberIndex_4a2_, 1);
            func_ov017_021ccb58(menu->memberIndex_4a2_, 1);
            func_ov017_021ccb58(menu->memberIndex_4a2_, 4);
            func_ov017_021ccb58(menu->memberIndex_4a2_, 7);
            func_ov017_021ccb58(menu->memberIndex_4a2_, 10);
        }
        RecordEquippedWardrobeItems_0206e424(func_0205ec34(), menu->memberIndex_4a2_);
        gameState->GetPartyMemberByIndex(menu->memberIndex_4a2_);
        Struct_ov003_02166a90_4* flagManager = (Struct_ov003_02166a90_4*)func_0205ec34();
        SetFlag_0206df6c(flagManager, flagManager->flags_8c_, 0x784, 1);
        menu->step_4bc_ = 0;
        ClearGlobalFlags_020466f4((GlobalFlags_02038598_4*)func_020d6c00(), 0x41);
        RebuildPartyOrders_ov017_02191234((unsigned char*)gameResources);
        if (isInnStaff != 0) {
            RestartMapDisplay_020dc2d0(0);
        }
        RebuildFieldPartyOrder_ov017_02191108(gameResources, 1, 1, 1, 1);
        LoadPartyMemberColors_020dc7e8(6, -1);
        LoadPartyMemberColors_020dc7e8(7, -1);
        int* wireless = (int*)func_0202ae18();
        if (wireless != 0 && IsLocalWirelessOn_0202b7d8(wireless) != 0) {
            func_ov017_021d0dbc();
        }
        if (IsLocalWirelessOn_0202b7d8((int*)func_0202ae18()) != 0) {
            SendObjectPosition_ov017_021cee78(menu->memberIndex_4a2_, 1);
        }
        return 1;
    }
    return 0;
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
