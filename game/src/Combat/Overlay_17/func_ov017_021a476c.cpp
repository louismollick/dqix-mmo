#include <globaldefs.h>
#include "GameState/GameState.h"
#include "GameState/Field3b0.h"
#include "Graphics/Vector.h"
#include "World/ZoneFeatures.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct NPCManager_0203dce4_2;
struct NPC_0203e0a0;
struct Struct_0203de84;
struct NPC_0203de84_2;
struct Struct_0203402c;
struct Struct_ov009_0218aa28 {
    int unknown_0_, unknown_4_, unknown_8_;
};

#if defined(jpn)
enum { Enum_ov017_021a476c_22308 = 0x54c4 };
#else
enum { Enum_ov017_021a476c_22308 = 0x5724 };
#endif

struct Struct_ov017_021a476c_8 {
    unsigned char state_0_;
};

struct Struct_ov017_021a476c_9 {
#if defined(jpn)
    char unknown_0_[0x34ec];
    void* pTaskQueue_36fc_;
    char unknown_34f0_[0x416c - 0x34f0];
    Struct_ov017_021a476c_8* pJoinRecord_441c_;
    char unknown_4170_[0x41e1 - 0x4170];
#else
    char unknown1_0_[0x36fc];
    void* pTaskQueue_36fc_;
    char unknown_3700_[0x441c - 0x3700];
    Struct_ov017_021a476c_8* pJoinRecord_441c_;
    char unknown_4420_[0x4491 - 0x4420];
#endif
    unsigned char unknown_4491_;
};

struct Struct_ov017_021a476c_10 {
    Object3D obj3D_0_;
#if defined(jpn)
    char unknown_ac_[0x180 - 0xac];
    unsigned int memberFlags_18c_;
    char unknown_184_[0x1a6 - 0x184];
#else
    char unknown1_ac_[0x18c - 0xac];
    unsigned int memberFlags_18c_;
    char unknown_190_[0x1b2 - 0x190];
#endif
    unsigned short battleId_1b2_;
};

struct Struct_ov017_021a476c {
    char unknown_0_[0xc];
    unsigned char unknown_c_0_ : 4;
    unsigned char hasMonsterZoneRules_c_4_ : 1;
};

struct Struct_ov017_021a476c_2 {
    unsigned short currentZoneID_0_;
    char unknown_2_[0x8 - 0x2];
    Struct_ov017_021a476c* pMapListEntry_8_;
};

struct Struct_ov017_021a476c_3 {
    unsigned int flags_0_;
};

struct Struct_ov017_021a476c_4 {
    unsigned short npcId_0_;
    unsigned char npcType_2_;
};

struct Struct_ov017_021a476c_5 {
    char unknown_0_[0xa];
    unsigned char unknown_a_0_ : 3;
    unsigned char promptMode_a_3_ : 3;
    char unknown_b_[0x10 - 0xb];
    Vector3fix position_10_;
};

struct Struct_ov017_021a476c_6 {
    unsigned char kind_0_;
    unsigned char spriteIndex_1_;
    short targetIndex_2_;
    unsigned char unknown_4_;
    char unknown_5_[3];
    int unknown_8_;
    int unknown_c_;
    short angleOffset_10_;
    short unknown_12_;
};

struct Struct_ov017_021a476c_7 {
    char unknown_0_[0x8c];
    unsigned char flags_8c_[1];
};

signed char data_ov017_021d76d8 = -1;
short data_ov017_021d76da = -1;
unsigned short data_ov017_021d83a8;

extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" Struct_ov017_021a476c_2* GetZone3D_02012fe4(void);
extern "C" void* func_0202ae18(void);
extern "C" int IsQueueEmpty_02046b08(void** queue);
extern "C" int FindTalkTargetNPC_ov017_021a4e88(int isTalkAreaOptional, unsigned short* scriptKey);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" Struct_ov017_021a476c_3* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2* npcManager, int index);
extern "C" Struct_ov017_021a476c_4* GetNPCData_02040528(int* npc);
extern "C" Struct_ov017_021a476c_5* GetNPCPlacement_02040538(NPC_0203e0a0* npc);
extern "C" unsigned char IsOnLadder_02039d7c(char* object);
extern "C" int IsPerformingGesture_020535c8(signed char* gameObject);
extern "C" int IsInPitfall_0203402c(Struct_0203402c* gameObject);
extern "C" void ResetInteractionPrompt_ov017_0219a674(unsigned char* prompt);
extern "C" void GetNPCPosition_020406f8(Struct_0203de84* outPosition, NPC_0203de84_2* npc);
extern "C" short GetAngleToTarget_ov017_021a4700(Struct_ov009_0218aa28* position, int facing, Struct_ov009_0218aa28* targetPosition);
extern "C" int func_ov017_0218daa8(void* arg0, Struct_ov009_0218aa28* arg1, int arg2, int arg3, unsigned char arg4);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" void SubmitInteractionPrompt_ov017_0219b33c(Struct_ov017_021a476c_9* gameResources, Struct_ov017_021a476c_6* candidate);
extern "C" int GetFollowedObjectIndex_02039860(void* object);
extern "C" unsigned int func_02039de8(unsigned char* arg0);
extern "C" Struct_ov017_021a476c_7* func_0205ec34(void);
extern "C" int func_ov017_0218d4ec(void* arg0, int arg1);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);

// USA: UpdateInteractionTarget_ov017_021a476c
extern "C" ARM void UpdateInteractionTarget_ov017_021a476c(Struct_ov017_021a476c_9* gameResources) {
    Struct_ov017_021a476c_6 npcPrompt;
    Struct_ov017_021a476c_6 memberPrompt;
    Vector3fix npcPosition;
    GameState* gameState = GameState::GetInstance();
    void* npcManager = GetNPCManager_0203cf4c();
    func_020100bc(gameState);
    GetMessageWindow_020421a0();
    Struct_ov017_021a476c_10* currentLeader = (Struct_ov017_021a476c_10*)gameState->GetUnknownGameObject();
    GameResources* globalResources = GetGameResources();
    Struct_ov017_021a476c_2* zone = GetZone3D_02012fe4();
    void* wireless = func_0202ae18();

    data_ov017_021d76da = -1;
    data_ov017_021d83a8 = 0;
    data_ov017_021d76d8 = -1;
    *(int*)((char*)gameState + Enum_ov017_021a476c_22308) = -1;

    if (gameResources->unknown_4491_ == 0 && !IsQueueEmpty_02046b08((void**)gameResources->pTaskQueue_36fc_)) {
        FindTalkTargetNPC_ov017_021a4e88(0, &data_ov017_021d83a8);
        return;
    }
    if (IsLocalWirelessOn_0202b7d8((int*)wireless) && gameResources->pJoinRecord_441c_->state_0_ != 0) {
        return;
    }
    data_ov017_021d76da = FindTalkTargetNPC_ov017_021a4e88(1, &data_ov017_021d83a8);
    if (data_ov017_021d76da >= 0) {
        Struct_ov017_021a476c_3* npc = GetNPCByIndex_0203dce4((NPCManager_0203dce4_2*)npcManager, data_ov017_021d76da);
        if (npc != NULL) {
            Struct_ov017_021a476c_4* npcData = GetNPCData_02040528((int*)npc);
            Struct_ov017_021a476c_5* placement = GetNPCPlacement_02040538((NPC_0203e0a0*)npc);
            if (npc->flags_0_ & 0x200) {
                return;
            }
            if (IsOnLadder_02039d7c((char*)currentLeader) != 0 || globalResources->unknown_4080_ != 0) {
                return;
            }
            if (IsBrightnessOutsideValidRange(globalResources, false)) {
                return;
            }
            if (IsPerformingGesture_020535c8((signed char*)currentLeader)) {
                return;
            }
            if (IsInPitfall_0203402c((Struct_0203402c*)currentLeader)) {
                return;
            }
            if (npcData != NULL && placement != NULL) {
                int angleLimit = 0x1922;
                ResetInteractionPrompt_ov017_0219a674((unsigned char*)&npcPrompt);
                npcPrompt.kind_0_ = 0;
                GetNPCPosition_020406f8((Struct_0203de84*)&npcPosition, (NPC_0203de84_2*)npc);
                npcPrompt.angleOffset_10_ = fix32abs(GetAngleToTarget_ov017_021a4700((Struct_ov009_0218aa28*)&currentLeader->obj3D_0_.position_, (short)currentLeader->obj3D_0_.rotation_.y, (Struct_ov009_0218aa28*)&npcPosition));
                if (zone->currentZoneID_0_ == 0x1901 && npcData->npcId_0_ == 0x6a) {
                    angleLimit = 0x25b3;
                    func_ov017_0218daa8(gameResources, (Struct_ov009_0218aa28*)&placement->position_10_, 0xccc, -0x199, 0);
                }
                if (npcPrompt.angleOffset_10_ < angleLimit) {
                    int isTargetIndexOmitted = 0;
                    int isPromptSuppressed = 0;
                    int promptMode = placement->promptMode_a_3_;
                    if (promptMode == 0) {
                        if (npcData->npcType_2_ == 1) {
                            npcPrompt.spriteIndex_1_ = 3;
                            isTargetIndexOmitted = 1;
                        }
                    } else if (promptMode == 1) {
                        npcPrompt.spriteIndex_1_ = 3;
                        isTargetIndexOmitted = 1;
                    } else if (promptMode == 2) {
                        npcPrompt.spriteIndex_1_ = 4;
                        isTargetIndexOmitted = 1;
                    } else if (promptMode == 3) {
                        if (IsNotLocalWirelessGuest_0202c508(func_0202ae18())) {
                            npcPrompt.spriteIndex_1_ = 0xf;
                        } else {
                            npcPrompt.spriteIndex_1_ = 2;
                        }
                    } else if (promptMode == 4) {
                        isPromptSuppressed = 1;
                    }
                    if (!isTargetIndexOmitted) {
                        npcPrompt.targetIndex_2_ = data_ov017_021d76da;
                    }
                    if (!isPromptSuppressed) {
                        SubmitInteractionPrompt_ov017_0219b33c(gameResources, &npcPrompt);
                    }
                }
            }
        }
    } else {
        Struct_ov017_021a476c_10* targetMember;
        Struct_ov017_021a476c_7* flagManager;
        int distance;
        int deltaY;
        int deltaZ;
        int deltaX;
        Struct_ov017_021a476c_10* member;
        int i;
        int nearestDeltaY;
        int nearestDeltaZ;
        int nearestDeltaX;
        int nearestDistance;
        int nearestMemberIndex;
        Struct_ov017_021a476c_10* searchLeader;
        GameState* searchGameState;
        Struct_ov017_021a476c_2* searchZone;
        void* taskQueue;
        GameResources* searchResources;
        if (!IsLocalWirelessOn_0202b7d8((int*)func_0202ae18())) {
            goto none;
        }
        searchResources = GetGameResources();
        taskQueue = searchResources->unknown_ptr_array_36fc[0];
        searchZone = GetZone3D_02012fe4();
        if (IsBrightnessOutsideValidRange(searchResources, false)) {
            nearestMemberIndex = -1;
            goto done;
        }
        if (searchZone->pMapListEntry_8_->hasMonsterZoneRules_c_4_) {
            nearestMemberIndex = -1;
            goto done;
        }
        if (IsQueueEmpty_02046b08((void**)taskQueue) == 0) {
            nearestMemberIndex = -1;
            goto done;
        }
        searchGameState = GameState::GetInstance();
        searchLeader = (Struct_ov017_021a476c_10*)searchGameState->GetUnknownGameObject();
        nearestMemberIndex = -1;
        nearestDistance = -1;
        nearestDeltaX = 0;
        nearestDeltaZ = 0;
        nearestDeltaY = 0;
        for (i = 0; i <= 3; i++) {
            member = (Struct_ov017_021a476c_10*)searchGameState->GetPartyMemberByIndex(i);
            if (member == NULL || member == searchLeader) {
                continue;
            }
            if (searchLeader->obj3D_0_.GetField06() != member->obj3D_0_.GetField06()) {
                continue;
            }
            if (member->obj3D_0_.unknown_0_ & 0x1000) {
                continue;
            }
            if (member->memberFlags_18c_ & 1) {
                continue;
            }
            if (GetFollowedObjectIndex_02039860(member) >= 0) {
                continue;
            }
            if (func_02039de8((unsigned char*)member)) {
                continue;
            }
            if (!member->obj3D_0_.IsVisible()) {
                continue;
            }
            Struct_02014900 memberPosition;
            Struct_02014900 leaderPosition;
            leaderPosition = *(Struct_02014900*)&searchLeader->obj3D_0_.position_;
            memberPosition = *(Struct_02014900*)&member->obj3D_0_.position_;
            deltaX = fix32abs(leaderPosition.unknown1_0_.x - memberPosition.unknown1_0_.x);
            deltaZ = fix32abs(leaderPosition.unknown1_0_.z - memberPosition.unknown1_0_.z);
            deltaY = fix32abs(leaderPosition.unknown1_0_.y - memberPosition.unknown1_0_.y);
            distance = deltaX + deltaZ;
            if (nearestDistance == -1 || distance < nearestDistance) {
                nearestMemberIndex = member->obj3D_0_.unknown_4_;
                nearestDistance = distance;
                nearestDeltaX = deltaX;
                nearestDeltaZ = deltaZ;
                nearestDeltaY = deltaY;
            }
        }
        if (nearestDeltaX < 0x1800 && nearestDeltaZ < 0x1800 && nearestDeltaY < 0xb33) {
            goto done;
        }
    none:
        nearestMemberIndex = -1;
    done:
        data_ov017_021d76d8 = nearestMemberIndex;
        if (data_ov017_021d76d8 >= 0) {
            targetMember = (Struct_ov017_021a476c_10*)gameState->GetPartyMemberByIndex(data_ov017_021d76d8);
            flagManager = func_0205ec34();
            if (targetMember->battleId_1b2_ == 0) {
                if (!func_ov017_0218d4ec(gameResources, data_ov017_021d76d8) ||
                    !func_0206dfb0((int)flagManager, flagManager->flags_8c_, 0x799)) {
                    ResetInteractionPrompt_ov017_0219a674((unsigned char*)&memberPrompt);
                    memberPrompt.kind_0_ = 0xa;
                    memberPrompt.angleOffset_10_ = fix32abs(GetAngleToTarget_ov017_021a4700((Struct_ov009_0218aa28*)&currentLeader->obj3D_0_.position_, (short)currentLeader->obj3D_0_.rotation_.y, (Struct_ov009_0218aa28*)&targetMember->obj3D_0_.position_));
                    if (memberPrompt.angleOffset_10_ < 0x1922) {
                        memberPrompt.targetIndex_2_ = data_ov017_021d76d8;
                        SubmitInteractionPrompt_ov017_0219b33c(gameResources, &memberPrompt);
                    }
                }
            }
        }
    }
    gameResources->unknown_4491_ = 0;
}
