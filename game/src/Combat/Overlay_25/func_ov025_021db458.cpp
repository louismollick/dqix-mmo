#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"
#include "World/Object3D.h"
#include "World/ZoneFeatures.h"

struct BattleAction_ov000_0215440c_2;
struct BattleAction_ov000_0215440c;
struct Struct_ov025_021db458 { char unknown_0_[0x20]; unsigned short combatantIndex_20_; char unknown_22_[0xe]; Struct_ov025_021db458* pNext_30_; };
struct Struct_ov025_021db458_2 { char unknown_0_[0xe]; short combatantIndices_e_[4]; char unknown_16_; unsigned char indexCount_17_; char unknown_18_[8]; Struct_ov025_021db458_2* pNext_20_; };
struct Struct_ov025_021db458_3 { char unknown_0_[4]; short objectIndex_4_; char unknown_6_[0x3e]; Struct_02014900 position_44_; };

struct Struct_ov025_021db458_4 {
#if defined(jpn)
    char unknown_0_[0x218];
    void* pBattle_29c_;
    char unknown_21c_[0xe10 - 0x21c];
    void* pAction_e94_;
    char unknown_e14_[0x5b41 - 0xe14];
#else
    char unknown1_0_[0x29c];
    void* pBattle_29c_;
    char unknown_2a0_[0xe94 - 0x2a0];
    void* pAction_e94_;
    char unknown_e98_[0x5951 - 0xe98];
#endif
    unsigned char combatantPlacement_5951_0_ : 2;
    unsigned char unknown_5951_2_ : 6;
};

extern "C" void* GetCurrentBattleAction_ov000_02160f20(void*);
extern "C" int CollectPartyCombatantIndices_ov000_0215e9fc(void* battle, short* indices, int maxCount, int filterFlags);
extern "C" int CollectAllEnemyCombatantIndices_ov000_0215ec1c(void* battle, short* indices, int maxCount, int arg3);
extern "C" int func_02049afc(unsigned char* arg0);
extern "C" void* __clear(void* arg0, int arg1);
extern "C" Struct_ov025_021db458* GetActionActor_ov000_02160094(BattleAction_ov000_0215440c_2*, int);
extern "C" Struct_ov025_021db458_2* GetActionTarget_ov000_021600f8(BattleAction_ov000_0215440c*, int);

// USA: SeparateSidesteppingCombatants_ov025_021db458
extern "C" ARM void SeparateSidesteppingCombatants_ov025_021db458(Struct_ov025_021db458_4* battleScene) {
    int radiusSum;
    int j;
    GetCurrentBattleAction_ov000_02160f20(battleScene);
    GameState* gameState = GameState::GetInstance();
    if (battleScene->combatantPlacement_5951_0_ != 2) return;
    void* action;
    short combatantIndices[16];
    int combatantCount = 0;
    combatantCount = combatantCount + CollectPartyCombatantIndices_ov000_0215e9fc(battleScene->pBattle_29c_, combatantIndices, 0x10, combatantCount);
    combatantCount = combatantCount + CollectAllEnemyCombatantIndices_ov000_0215ec1c(battleScene->pBattle_29c_, combatantIndices + combatantCount, 0x10 - combatantCount, 0);
    for (int i = 0; i < combatantCount; i++) {
        GameObject* combatant = gameState->GetCombatantByIndex(combatantIndices[i]);
        if (!combatant) continue;
        if (!func_02049afc((unsigned char*)combatant) || (action = battleScene->pAction_e94_) == 0) continue;
        Struct_02014900 push;
        Struct_02014900 otherPosition;
        Struct_02014900 position;
        Struct_02014900 totalPush;
        Struct_ov025_021db458* firstActor;
        GameState* separationGameState = GameState::GetInstance();
        __clear(&totalPush.unknown1_0_, sizeof(totalPush));
        Struct_ov025_021db458_3* sidestepper = (Struct_ov025_021db458_3*)combatant;
        int k;
        short* otherIndexCursor = combatantIndices;
        position = sidestepper->position_44_;
        position.unknown1_0_.y = 0xcc;
        firstActor = GetActionActor_ov000_02160094((BattleAction_ov000_0215440c_2*)action, 0);
        Struct_ov025_021db458_2* firstTarget = GetActionTarget_ov000_021600f8((BattleAction_ov000_0215440c*)action, 0);
        Struct_ov025_021db458* actor = firstActor;
        int sidestepperIndex = sidestepper->objectIndex_4_;
        for (; actor; actor = actor->pNext_30_) {
            if (actor->combatantIndex_20_ == sidestepper->objectIndex_4_) goto next;
        }
        for (Struct_ov025_021db458_2* target = firstTarget; target; target = target->pNext_20_) {
            short* targetIndexCursor = target->combatantIndices_e_;
            for (j = 0; j < target->indexCount_17_; j++, targetIndexCursor++) {
                if (*targetIndexCursor == sidestepperIndex) goto next;
            }
        }
        for (k = 0; k < (short)combatantCount; otherIndexCursor++, k++) {
            Struct_ov025_021db458* otherActor;
            int isOtherNonActor = 1;
            for (otherActor = firstActor; otherActor; otherActor = otherActor->pNext_30_) {
                if (otherActor->combatantIndex_20_ == *otherIndexCursor) { isOtherNonActor = 0; break; }
            }
            if (!isOtherNonActor || *otherIndexCursor == sidestepper->objectIndex_4_) continue;
            GameObject* otherCombatant = separationGameState->GetGameObjectByIndex(*otherIndexCursor);
            if (!otherCombatant) continue;
            radiusSum = combatant->obj3D_.GetRadius();
            radiusSum += otherCombatant->obj3D_.GetRadius();
            otherPosition = ((Struct_ov025_021db458_3*)otherCombatant)->position_44_;
            otherPosition.unknown1_0_.y = 0xcc;
            int distance = Vector3fix_Distance(&position.unknown1_0_, &otherPosition.unknown1_0_);
            if (distance <= 0 || distance >= (radiusSum >> 1)) continue;
            Vector3fix_Subtract(&position.unknown1_0_, &otherPosition.unknown1_0_, &push.unknown1_0_);
            Vector3fixMultiplyScalar(&push.unknown1_0_, fix32_Divide(((radiusSum >> 1) - distance) >> 2, distance), &push.unknown1_0_);
            Vector3fix_Add(&totalPush.unknown1_0_, &push.unknown1_0_, &totalPush.unknown1_0_);
        }
        Vector3fix_Add(&position.unknown1_0_, &totalPush.unknown1_0_, &position.unknown1_0_);
        sidestepper->position_44_.unknown1_0_ = position.unknown1_0_;
    next:;
    }
}

void force_emission_of_vector3_copy_assignment_operator(Vector3fix* a)
{
    *a = *a;
}
