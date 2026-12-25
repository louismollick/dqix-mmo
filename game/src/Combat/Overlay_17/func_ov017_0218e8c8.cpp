#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Brightness.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct Struct_ov017_0218e8c8 {
    unsigned char unknown_0_[2];
    unsigned char isQueued_2_;
    unsigned char isRunning_3_;
};

struct Struct_ov017_0218e8c8_2 {
#if defined(jpn)
    unsigned char unknown_0_[0x3508];
#else
    unsigned char unknown1_0_[0x3718];
#endif

    Struct_ov017_0218e8c8* pBattleManager_3718_;
#if defined(jpn)
    unsigned char unknown_350c_[0x3910 - 0x350c];
#else
    unsigned char unknown_371c_[0x3b30 - 0x371c];
#endif

    Struct_ov017_0218e8c8* pPlayerJoinTask_3b30_;
};

extern "C" char* GetZone3D_02012fe4(void);
extern "C" int IsQuestersRestZone_020981e4(int, int);
extern "C" unsigned short GetBattleManagerState_ov017_021b8480(void* battleManager);
extern "C" unsigned char* func_ov017_021b8478(void* arg0);
extern "C" int GetCombatantAppearanceFlags_ov017_02191b58(void*, int);
extern "C" int IsPartyMemberInBattle_020a35e0(unsigned char* battleSetup, unsigned char partyMemberIndex);
extern "C" void DrawPartyMember_ov017_0218eafc(Struct_ov017_0218e8c8_2* gameResources, int memberIndex);
extern "C" int IsFadeInOnMove_02039d68(unsigned char* object);
extern "C" int DrawGameObject_02032fdc(void* gameObject, int isClippingApplied, int drawnPosition);
extern "C" void DrawPartyMemberShadow_ov017_0218dba0(int memberIndex);

// USA: DrawPartyMembers_ov017_0218e8c8
extern "C" ARM void DrawPartyMembers_ov017_0218e8c8(Struct_ov017_0218e8c8_2* gameResources, int zoneId, int drawPass) {
#if defined(jpn)
 enum {Enum_ov017_0218e8c8_2112=0x860};
#else
 enum {Enum_ov017_0218e8c8_2112=0x840};
#endif
    GameState* gameState = GameState::GetInstance();
    char* zone = GetZone3D_02012fe4();
    int isQuestersRest = 0;
    if (IsQuestersRestZone_020981e4((int)(zone + Enum_ov017_0218e8c8_2112), zoneId)) {
        isQuestersRest = 1;
    }

    unsigned char* battleSetup = NULL;
    if ((gameResources->pBattleManager_3718_->isRunning_3_ != 0 && GetBattleManagerState_ov017_021b8480(gameResources->pBattleManager_3718_) == 0) ||
        (gameResources->pPlayerJoinTask_3b30_->isRunning_3_ != 0 && gameResources->pBattleManager_3718_->isQueued_2_ != 0)) {
        battleSetup = func_ov017_021b8478(gameResources->pBattleManager_3718_);
    }

    for (int i = 0; i < 4; i++) {
        unsigned char appearanceFlags = GetCombatantAppearanceFlags_ov017_02191b58(gameResources, i) | 2;
        if (drawPass == 1) {
            if (appearanceFlags != 0) continue;
        } else if (drawPass == 2 && appearanceFlags == 0) {
            continue;
        }

        int isHiddenByHeadPart = 0;
        GameObject* partyMemberBase = GetPartyMemberBaseByIndex_0200ff1c(gameState, i);
        GameObject* headPart = gameState->GetGameObjectByIndex(i * 0xc + 0x14);
        if (partyMemberBase == NULL) continue;

        if (TestFlags08((GameResources*)gameResources, 2) == 0 && partyMemberBase->obj3D_.GetFlag(0x800000) == 0) {
            if (zoneId != partyMemberBase->obj3D_.GetField06()) continue;
        } else if (TestFlags08((GameResources*)gameResources, 4) != 0) {
            if (zoneId != partyMemberBase->obj3D_.GetField06()) continue;
        }

        if (battleSetup != NULL && IsPartyMemberInBattle_020a35e0(battleSetup, i) == 0) continue;

        if (isQuestersRest && headPart != NULL) {
            if (headPart->obj3D_.unknown_2_ == 0x2347 || headPart->obj3D_.unknown_2_ == 0x2348 ||
                headPart->obj3D_.unknown_2_ == 0x2349) {
                isHiddenByHeadPart = 1;
            }
        }
        if (isHiddenByHeadPart) continue;

        DrawPartyMember_ov017_0218eafc(gameResources, i);
    }

    GameObject* extraFollower = gameState->GetPartyMemberByIndex(0xce);
    if (extraFollower != NULL && !IsFadeInOnMove_02039d68((unsigned char*)extraFollower) && DrawGameObject_02032fdc(extraFollower, 1, 0)) {
        DrawPartyMemberShadow_ov017_0218dba0(0xce);
    }
}
