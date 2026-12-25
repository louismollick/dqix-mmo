#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Input/Input.h"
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


struct LocalWireless_0202c1a4;
struct Party_02048150;

struct Struct_ov017_02192700_2 {
    unsigned char type_0_;
    unsigned char unknown_1_;
    unsigned char isQueued_2_;
};

struct Struct_ov017_02192700_3 {
    unsigned short unknown_0_;
    unsigned short slotIndex_2_0_ : 2;
};

struct Struct_ov017_02192700_4 {
    unsigned int flags00_0_;
#if defined(jpn)
    char unknown_4_[0x34e8 - 0x4];
    Struct_ov017_02192700_3* pActiveZone_36f8_;
    char unknown_34ec_[0x3994 - 0x34ec];
#else
    char unknown1_4_[0x36f8 - 0x4];
    Struct_ov017_02192700_3* pActiveZone_36f8_;
    char unknown_36fc_[0x3bb4 - 0x36fc];
#endif
    Struct_ov017_02192700_2* pDeadMemberMessageTask_3bb4_;
};

struct Struct_ov017_02192700_5 {
    Object3D obj3D_0_;
    short fallSpeed_ac_;
    char unknown_ae_[0xb2 - 0xae];
    unsigned short moveSpeed_b2_;
    char unknown_b4_[0xc2 - 0xb4];
    unsigned char touchingMemberMask_c2_0_ : 4;
#if defined(jpn)
    char unknown1_c3_[0x180 - 0xc3];
#else
    char unknown_c3_[0x18c - 0xc3];
#endif
    unsigned int memberFlags_18c_;
};

extern "C" void ResetInteractionPrompt_ov017_0219a674(unsigned char* prompt);

struct Struct_01ff91ac_18 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    short unknown_2_;
    unsigned char unknown_4_;
    char unknown_5_[3];
    int unknown_8_;
    int unknown_c_;
    short unknown_10_;
    short unknown_12_;
};

struct Struct_ov017_02192700 {
    char unknown_0_[0x8c];
    unsigned char flags_8c_[1];
};

extern "C" LocalWireless_0202c1a4* func_0202ae18(void);
extern "C" Struct_ov017_02192700* func_0205ec34(void);
extern "C" struct ActiveZone_020fdd44* GetActiveZones_02027ca4(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);
extern "C" int func_ov017_02194140(Struct_ov017_02192700_5* arg0, Struct_ov017_02192700_5* arg1);
extern "C" int IsFadeInOnMove_02039d68(unsigned char* object);
extern "C" void* GetParty_02010828(GameState* gameState);
extern "C" int IsInParty_02086ef0(Party_02048150* party, int objectIndex);
extern "C" void SubmitInteractionPrompt_ov017_0219b33c(Struct_ov017_02192700_4* gameResources, Struct_01ff91ac_18* candidate);
extern "C" void ResetPartyMemberMessageTask_ov017_021c316c(Struct_ov017_02192700_2* task, int partyMemberIndex);
extern "C" int func_ov017_0218d4ec(void* arg0, int arg1);
extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);
extern "C" int GetFollowedObjectIndex_02039860(void* object);
extern "C" void UpdateGameObjectCollision_ov017_0219344c(Struct_ov017_02192700_5* object, int isWallAttributeUpdateEnabled, int previousPosition, int stepCount, int hasHitNPC, int hasHitObstacle);

static inline Struct_ov017_02192700_4* inline_ov017_02192700() {
    Struct_ov017_02192700_4* var0 = (Struct_ov017_02192700_4*)GetGameResources();
    Struct_01ff91ac_18 var1;
    ResetInteractionPrompt_ov017_0219a674((unsigned char*)&var1);
    var1.unknown_0_ = 1;
    SubmitInteractionPrompt_ov017_0219b33c(var0, &var1);
    return var0;
}

static inline void inline_ov017_02192700_2(Struct_01ff91ac_18* arg0) {
    ResetInteractionPrompt_ov017_0219a674((unsigned char*)arg0);
    arg0->unknown_0_ = 0xd;
    arg0->unknown_1_ = 0x11;
}

static inline void inline_ov017_02192700_3(Struct_ov017_02192700_4* arg0, Struct_ov017_02192700_5* arg1) {
    Struct_01ff91ac_18 var0;
    inline_ov017_02192700_2(&var0);
    var0.unknown_2_ = arg1->obj3D_0_.unknown_4_;
    SubmitInteractionPrompt_ov017_0219b33c(arg0, &var0);
}

// USA: UpdateMemberContactsAndMonsterCollision_ov017_02192700
extern "C" ARM void UpdateMemberContactsAndMonsterCollision_ov017_02192700(Struct_ov017_02192700_4* gameResources) {
    if ((TestFlags00((GameResources*)(&gameResources->flags00_0_), 0x20) != 0 && g_keyManager.TestKeysHeld(1) != 0) ||
        TestFlags00((GameResources*)(&gameResources->flags00_0_), 0x2000) != 0) {
        return;
    }
    GameState* gameState = GameState::GetInstance();
    LocalWireless_0202c1a4* wireless = func_0202ae18();
    Struct_ov017_02192700* flagManager = func_0205ec34();
    Struct_ov017_02192700_5* currentLeader = (Struct_ov017_02192700_5*)gameState->GetUnknownGameObject();
    if (currentLeader == NULL) {
        return;
    }
    unsigned short zoneId = currentLeader->obj3D_0_.GetField06();
    GetActiveZones_02027ca4();
    Struct_ov017_02192700_3* activeZone = gameResources->pActiveZone_36f8_;
    if (IsLocalWirelessOn_0202b7d8((int*)wireless)) {
        for (int i = 0; i <= 3; i++) {
            Struct_ov017_02192700_5* member = (Struct_ov017_02192700_5*)gameState->GetPartyMemberByIndex(i);
            if (member == NULL || member == currentLeader) {
                continue;
            }
            if (zoneId != member->obj3D_0_.GetField06()) {
                continue;
            }
            if ((member->memberFlags_18c_ & 1) && member->obj3D_0_.GetInheritedAlpha() > 0) {
                if (!func_ov017_02194140(currentLeader, member)) {
                    continue;
                }
                GameState* memberCheckGameState = GameState::GetInstance();
                Struct_ov017_02192700_5* fetchedMember = (Struct_ov017_02192700_5*)memberCheckGameState->GetPartyMemberByIndex(member->obj3D_0_.unknown_4_);
                if (fetchedMember->obj3D_0_.GetField06() != member->obj3D_0_.GetField06()) {
                    continue;
                }
                if (fetchedMember->obj3D_0_.GetInheritedAlpha() <= 0) {
                    continue;
                }
                if (fetchedMember->obj3D_0_.GetAlphaScaleFactor() <= 0) {
                    continue;
                }
                if (!fetchedMember->obj3D_0_.IsVisible()) {
                    continue;
                }
                if (IsFadeInOnMove_02039d68((unsigned char*)fetchedMember)) {
                    continue;
                }
                Party_02048150* party = (Party_02048150*)GetParty_02010828(memberCheckGameState);
                if (party == NULL) {
                    continue;
                }
                if (IsInParty_02086ef0(party, member->obj3D_0_.unknown_4_)) {
                    continue;
                }
                Struct_ov017_02192700_4* gameResources = inline_ov017_02192700();
                if (gameResources->pDeadMemberMessageTask_3bb4_->isQueued_2_ == 0) {
                    ResetPartyMemberMessageTask_ov017_021c316c(gameResources->pDeadMemberMessageTask_3bb4_, member->obj3D_0_.unknown_4_ & 0xff);
                }
                continue;
            }
            if (func_ov017_0218d4ec(gameResources, member->obj3D_0_.unknown_4_) &&
                func_0206dfb0((int)flagManager, flagManager->flags_8c_, 0x799) &&
                func_ov017_02194140(currentLeader, member)) {
                inline_ov017_02192700_3((Struct_ov017_02192700_4*)GetGameResources(), member);
            }
            if (GetFollowedObjectIndex_02039860(member) >= 0) {
                continue;
            }
            if (!member->obj3D_0_.IsVisible()) {
                continue;
            }
            int objectIndex = member->obj3D_0_.unknown_4_;
            if (func_ov017_02194140(currentLeader, member)) {
                if (!(currentLeader->touchingMemberMask_c2_0_ & (1 << objectIndex))) {
                    currentLeader->touchingMemberMask_c2_0_ |= 1 << objectIndex;
                    currentLeader->moveSpeed_b2_ = 0;
                }
            } else {
                currentLeader->touchingMemberMask_c2_0_ &= ~(1 << objectIndex);
            }
        }
    }
    if (!IsLocalWirelessOn_0202b7d8((int*)wireless) || !GetOwnProtagonistObjectIndex_0202c1a4(wireless)) {
        for (int monsterIndex = 0x70; monsterIndex <= 0x9f; monsterIndex++) {
            Struct_ov017_02192700_5* monster = (Struct_ov017_02192700_5*)GameState::GetInstance()->GetMaybeFieldMonsterByIndex(monsterIndex);
            if (monster == NULL || monster->obj3D_0_.unknown_2_ < 0) {
                continue;
            }
            Vector3i position = monster->obj3D_0_.position_;
            position.y -= monster->fallSpeed_ac_;
            if (position.y < -0x1e000) {
                position.y = 0x1e000;
            }
            monster->obj3D_0_.position_ = position;
            if (monster->obj3D_0_.GetField06() == currentLeader->obj3D_0_.GetField06()) {
                UpdateGameObjectCollision_ov017_0219344c(monster, 0, 0, 0, 0, 0);
            }
        }
    } else if (activeZone != NULL) {
        for (int i = 0; i <= 12; i++) {
            Struct_ov017_02192700_5* monster = (Struct_ov017_02192700_5*)GameState::GetInstance()->GetMaybeFieldMonsterByIndex(i + (activeZone->slotIndex_2_0_ * 12 + 0x70));
            if (monster == NULL || monster->obj3D_0_.unknown_2_ < 0) {
                continue;
            }
            UpdateGameObjectCollision_ov017_0219344c(monster, 0, 0, 0, 0, 0);
        }
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
