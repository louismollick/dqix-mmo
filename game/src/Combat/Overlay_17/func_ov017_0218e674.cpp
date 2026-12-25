#include <globaldefs.h>
#include "GameState/Field3b0.h"
#include "GameState/GameState.h"
#include "Input/Input.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

struct LocalWireless_0202b2f0;
struct Struct_ov017_0218e674;
struct Struct_02037d88_11;

struct Struct_ov017_0218e674_2 {
    char unknown_0_[0xf78];
    unsigned char memberObjectIndices_f78_[4];
    unsigned char memberCount_f7c_;
};

extern "C" struct LocalWireless_0202b2f0* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(struct LocalWireless_0202b2f0* wireless);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void UpdateFieldPartyMember_02037d88(GameObject* partyMember);
extern "C" void MoveFieldPartyMember_ov017_0218e210(int objectIndex, int isCollisionEnabled);
extern "C" int IsEventTaskActive_ov017_021bd3a4(struct Struct_ov017_0218e674* eventTask);
extern "C" void SleepOrCycleCurrentContext_020d9834(int milliseconds);
extern "C" int GetFollowedObjectIndex_02039860(void* object);
extern "C" int GetFollowLineIndex_02039874(void* object);
extern "C" void UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(void* object, void* isWallAttributeUpdateEnabled);
extern "C" void UpdatePartyMemberBase_02052ae8(struct Struct_02037d88_11* partyMember);
extern "C" Object3D* GetWingsObject_ov017_021bdbc0(unsigned char* gameResources);

// USA: MoveFieldPartyMembers_ov017_0218e674
extern "C" ARM void MoveFieldPartyMembers_ov017_0218e674(unsigned char* gameResources) {
#if defined(jpn)
 enum {Enum_ov017_0218e674_1844=0x524, Enum_ov017_0218e674_396=0x180};
#else
 enum {Enum_ov017_0218e674_1844=0x734, Enum_ov017_0218e674_396=0x18c};
#endif
    GameState* gameState = GameState::GetInstance();
    func_0202ae18();
    if (func_020100bc(gameState) == 0) return;

    struct Struct_ov017_0218e674_2* party = (struct Struct_ov017_0218e674_2*)GetParty_02010828(gameState);
    int isMemberMoved[4];
    __clear(isMemberMoved, sizeof(isMemberMoved));
    gameState->GetEffectiveDeltaTime();

    int isCollisionEnabled = 1;
    if ((TestFlags00((GameResources*)gameResources, 0x20) != 0 && g_keyManager.TestKeysHeld(isCollisionEnabled) != 0) ||
        TestFlags00((GameResources*)gameResources, 0x2000) != 0) {
        isCollisionEnabled = 0;
    }
    if (IsEventTaskActive_ov017_021bd3a4(*(struct Struct_ov017_0218e674**)(gameResources + 0x3000 + Enum_ov017_0218e674_1844)) != 0) {
        isCollisionEnabled = 0;
    }
    int hasExtraSleeps = 0;
    if (TestFlags00((GameResources*)gameResources, 0x4000) != 0) hasExtraSleeps = 1;

    int updatedCount = 0;
    for (int i = 0; i < party->memberCount_f7c_; i++) {
        if (updatedCount != 0 && hasExtraSleeps != 0) SleepOrCycleCurrentContext_020d9834(1);
        int memberObjectIndex = party->memberObjectIndices_f78_[i];
        updatedCount++;
        isMemberMoved[memberObjectIndex] = 1;
        MoveFieldPartyMember_ov017_0218e210(memberObjectIndex, isCollisionEnabled);
    }

    for (int i = 0; i < 4; i++) {
        if (isMemberMoved[i] != 0) continue;
        GameObject* otherMember = gameState->GetPartyMemberByIndex(i);
        if (otherMember == NULL) continue;
        if (updatedCount != 0 && hasExtraSleeps != 0) SleepOrCycleCurrentContext_020d9834(1);
        updatedCount++;
        if (IsLocalWirelessGuest_0202c540(func_0202ae18()) != 0 &&
            otherMember->obj3D_.GetField06() == gameState->GetUnknownGameObject()->obj3D_.GetField06() &&
            ((otherMember->obj3D_.unknown_0_ & 0x1000) != 0 ||
             (otherMember->obj3D_.unknown_4_ == 0 && (*(unsigned int*)((char*)otherMember + Enum_ov017_0218e674_396) & 1) != 0)) &&
            GetFollowedObjectIndex_02039860(otherMember) >= 0) {
            isMemberMoved[i] = 1;
            UpdateFieldPartyMember_02037d88(otherMember);
            UpdateGameObjectCollisionAtCurrentPosition_ov017_02193428(otherMember, NULL);
        } else if (GetFollowLineIndex_02039874(otherMember) != 0) {
            UpdateFieldPartyMember_02037d88(otherMember);
        } else {
            UpdatePartyMemberBase_02052ae8((struct Struct_02037d88_11*)otherMember);
        }
    }

    Object3D* wingsObject = GetWingsObject_ov017_021bdbc0(gameResources);
    if (wingsObject != NULL) wingsObject->AdvanceEffects();

    if (gameState->GetPartyMemberByIndex(0xce) == NULL) return;
    if (updatedCount != 0 && hasExtraSleeps != 0) SleepOrCycleCurrentContext_020d9834(1);
    MoveFieldPartyMember_ov017_0218e210(0xce, isCollisionEnabled);
}
