#include <globaldefs.h>
#include "Combat/CombatantRecovery.h"
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202c1a4;
struct Struct_02033b58;

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);
extern "C" int ClearStatusFlags_02048418(unsigned char* gameObject, unsigned short statusFlags);
extern "C" void SetMotionKeepingAnimation_02033b58(struct Struct_02033b58* object, unsigned char motion);
extern "C" void SendPartyMemberStatusValues_ov017_021c9d2c(int memberIndex, unsigned short currHP, unsigned short maxHP, unsigned short currMP, int maxMP, unsigned int statusFlags, unsigned char keptTension, int updateDeathState, int recalculateStats);
extern "C" void RebuildFieldPartyOrder_ov017_02191108(void* gameResources, int resumeFollowing, int updatePlayerControl, int clearFollowTrails, int recomputeCameraOffset);

static inline unsigned short inline_ov017_021bd5d0_4(const BaseCombatStats* arg0) {
    return arg0->primaryStats.maxMP;
}
static inline unsigned short inline_ov017_021bd5d0_5(const BaseCombatStats* arg0) {
    return arg0->primaryStats.maxHP;
}

// USA: func_ov017_021bd5d0
extern "C" ARM void func_ov017_021bd5d0(void) {
    GameState* var0 = GameState::GetInstance();
    void* var1 = func_0202ae18();
    GameObject* var2 = var0->GetGameObjectByIndex(0);
    void* var3 = GetGameResources();
    struct Struct_020200c0* var4 = var2->unknown_ac_.unknown_84_;

    if (var4->inline_ov017_021bd5d0() & 1) {
        if (IsLocalWirelessOn_0202b7d8((int*)var1) && GetOwnProtagonistObjectIndex_0202c1a4((struct LocalWireless_0202c1a4*)var1) == 0) {
            RevivePartyMemberFromCoffin_02053fe4(var2, 1, 0);
            ClearStatusFlags_02048418((unsigned char*)var2, 1);

            var4 = var2->unknown_ac_.unknown_84_;
            struct BaseCombatStats* var5 = var2->baseStats_;
            unsigned char var6 = var4->inline_ov017_021bd5d0_3();
            unsigned int var7 = var4->inline_ov017_021bd5d0();
            unsigned short var8 = inline_ov017_021bd5d0_4(var5);
            unsigned short var9 = inline_ov017_021bd5d0_5(var5);
            unsigned short var10 = var4->inline_ov017_021bd5d0_2();
            SendPartyMemberStatusValues_ov017_021c9d2c(var2->obj3D_.unknown_4_, 1, var9, var10, var8, var7, var6, 1, 0);

            SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)var2, 0);
            var2->unknown_ac_.unknown_b2_ = 0;
        } else if (IsLocalWirelessOn_0202b7d8((int*)var1) == 0) {
            RevivePartyMemberFromCoffin_02053fe4(var2, 1, 0);
            ClearStatusFlags_02048418((unsigned char*)var2, 1);
            SetMotionKeepingAnimation_02033b58((struct Struct_02033b58*)var2, 0);
            var2->unknown_ac_.unknown_b2_ = 0;
        }
        RebuildFieldPartyOrder_ov017_02191108(var3, 1, 1, 1, 0);
    }
}
