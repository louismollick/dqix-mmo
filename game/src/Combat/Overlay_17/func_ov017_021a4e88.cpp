#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

typedef Vector3fix Type_ov017_021a4e88;

struct Struct_ov017_021a4e88 {
    Type_ov017_021a4e88 offset_0_;
    int radius_c_;
};

struct Struct_ov017_021a4e88_2 {
    int scriptKey_0_;
    int maxX_4_;
    int maxZ_8_;
    int minX_c_;
    int minZ_10_;
    Struct_ov017_021a4e88_2* pNext_14_;
};

struct Struct_ov017_021a4e88_3 {
    char unknown_0_[0xb];
    unsigned char linkedNPCId_b_;
    char unknown_c_[0x40 - 0xc];
    Struct_ov017_021a4e88_2* pTalkAreas_40_;
    char unknown_44_[0x5c - 0x44];
    Struct_ov017_021a4e88* pCollisionCircle_5c_;
};

struct Struct_ov017_021a4e88_4 {
    unsigned int flags_0_;
};

struct Struct_ov017_021a4e88_5 {
    char unknown_0_[0x44];
    Type_ov017_021a4e88 position_44_;
    Type_ov017_021a4e88 rotation_50_;
};

struct Struct_ov017_021a4e88_6 {
#if defined(jpn)
    char unknown_0_[0x3e60];
#else
    char unknown1_0_[0x4080];
#endif
    int isGestureMenuActive_4080_;
};

extern "C" void* GetNPCManager_0203cf4c(void);
extern "C" void __clear(void* arg0, int arg1);
struct NPCManager_0203dce4_2;
extern "C" Struct_ov017_021a4e88_4* GetNPCByIndex_0203dce4(NPCManager_0203dce4_2*, int);
extern "C" void func_02040648(unsigned int*);
extern "C" void func_02040658(unsigned int*);
extern "C" void func_02040bcc(char*);
struct Struct_0203de84;
struct NPC_0203de84_2;
extern "C" void GetNPCPosition_020406f8(Struct_0203de84* outPosition, NPC_0203de84_2* npc);
struct NPC_0203e0a0;
extern "C" Struct_ov017_021a4e88_3* GetNPCPlacement_02040538(NPC_0203e0a0*);
extern "C" Struct_ov017_021a4e88_4* FindNPCById_0203df78(void* npcManager, int id);
extern "C" int IsPerformingGesture_020535c8(signed char*);
struct Struct_ov009_0218aa28;
extern "C" short GetAngleToTarget_ov017_021a4700(Struct_ov009_0218aa28*, int, Struct_ov009_0218aa28*);
extern "C" unsigned char* GetNPCData_02040528(int*);
int fix32abs(int x);

static inline short inline_ov017_021a4e88(Type_ov017_021a4e88* arg0, int arg1, Struct_ov017_021a4e88_4* arg2) {
    Type_ov017_021a4e88 var0;
    GetNPCPosition_020406f8((Struct_0203de84*)&var0, (NPC_0203de84_2*)arg2);
    return GetAngleToTarget_ov017_021a4700((Struct_ov009_0218aa28*)arg0, arg1, (Struct_ov009_0218aa28*)&var0);
}

// USA: FindTalkTargetNPC_ov017_021a4e88
extern "C" ARM int FindTalkTargetNPC_ov017_021a4e88(int isTalkAreaOptional, unsigned short* scriptKey) {
    GameState* gameState = GameState::GetInstance();
    void* npcManager = GetNPCManager_0203cf4c();
    Struct_ov017_021a4e88_6* gameResources = (Struct_ov017_021a4e88_6*)GetGameResources();
    Struct_ov017_021a4e88_5* currentLeader = (Struct_ov017_021a4e88_5*)gameState->GetUnknownGameObject();
    if (currentLeader == NULL) {
        return -1;
    }
    Type_ov017_021a4e88 leaderPosition = currentLeader->position_44_;
    Type_ov017_021a4e88 leaderRotation = currentLeader->rotation_50_;
    int targetNPCIndex = -1;
    int smallestAngleOutsideArea = 0x3244;
    int talkDistanceLimit = 0x1c00;
    unsigned short scriptKeys[0x20];
    __clear(scriptKeys, sizeof(scriptKeys));
    int scriptKeyIndex = -1;
    short smallestAngle = 0x3244;
    for (int i = 0; i < 0x20; i++) {
        Struct_ov017_021a4e88_4* npc = GetNPCByIndex_0203dce4((NPCManager_0203dce4_2*)npcManager, i);
        if (npc == NULL) {
            continue;
        }
        func_02040648((unsigned int*)npc);
        int isCollisionDisabled;
        if (npc->flags_0_ & 0x40000) {
            isCollisionDisabled = 1;
        } else {
            isCollisionDisabled = 0;
        }
        npc->flags_0_ &= ~0x40000;
        Type_ov017_021a4e88 npcPosition = ((Type_ov017_021a4e88 (*)(Struct_ov017_021a4e88_4*))GetNPCPosition_020406f8)(npc);
        int isInTalkArea = 0;
        int talkRange = 0x1800;
        Struct_ov017_021a4e88_3* placement = GetNPCPlacement_02040538((NPC_0203e0a0*)npc);
        if (placement != NULL) {
            if (placement->pCollisionCircle_5c_ != NULL) {
                Vector3fix_Add(&npcPosition, &placement->pCollisionCircle_5c_->offset_0_, &npcPosition);
                talkRange = placement->pCollisionCircle_5c_->radius_c_ + 0x1000;
                talkDistanceLimit = placement->pCollisionCircle_5c_->radius_c_ + 0x1400;
            }
            for (Struct_ov017_021a4e88_2* talkArea = placement->pTalkAreas_40_; talkArea != NULL; talkArea = talkArea->pNext_14_) {
                if (leaderPosition.x < talkArea->maxX_4_ && leaderPosition.z < talkArea->maxZ_8_ && leaderPosition.x > talkArea->minX_c_ && leaderPosition.z > talkArea->minZ_10_) {
                    scriptKeys[i] = talkArea->scriptKey_0_;
                    isInTalkArea = 1;
                    break;
                }
            }
        }
        if (isInTalkArea == 0) {
            if (talkRange < fix32abs(leaderPosition.x - npcPosition.x)) {
                continue;
            }
            if (talkRange < fix32abs(leaderPosition.z - npcPosition.z)) {
                continue;
            }
        }
        if (isCollisionDisabled) {
            npc->flags_0_ |= 0x40000;
        }
        func_02040658((unsigned int*)npc);
        func_02040bcc((char*)npc);
        if (placement->linkedNPCId_b_ != 0) {
            Struct_ov017_021a4e88_4* linkedNPC = FindNPCById_0203df78(npcManager, placement->linkedNPCId_b_);
            if (linkedNPC != NULL) {
                func_02040658((unsigned int*)linkedNPC);
                func_02040bcc((char*)linkedNPC);
                linkedNPC->flags_0_ |= 0x20000;
            }
        }
        if ((npc->flags_0_ & 0x200) || gameResources->isGestureMenuActive_4080_ != 0) {
            continue;
        }
        if (IsPerformingGesture_020535c8((signed char*)currentLeader)) {
            continue;
        }
        int angleOffset = (short)fix32abs(inline_ov017_021a4e88(&leaderPosition, (short)leaderRotation.y, npc));
        if (angleOffset > smallestAngle) {
            continue;
        }
        if (isInTalkArea) {
            targetNPCIndex = i;
            scriptKeyIndex = i;
            smallestAngle = angleOffset;
            continue;
        }
        unsigned char* npcData = GetNPCData_02040528((int*)npc);
        if (isTalkAreaOptional == 0 || npcData[2] == 1) {
            continue;
        }
        if (Vector3fix_Distance(&leaderPosition, &npcPosition) < talkDistanceLimit && angleOffset < 0x3244 && angleOffset < smallestAngleOutsideArea) {
            smallestAngleOutsideArea = angleOffset;
            targetNPCIndex = i;
            scriptKeyIndex = i;
            smallestAngle = angleOffset;
        }
    }
    if (scriptKeyIndex >= 0) {
        *scriptKey = scriptKeys[scriptKeyIndex];
    }
    return targetNPCIndex;
}
