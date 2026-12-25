#if defined(jpn)
enum { Enum_ov017_021cbcc0_1816 = 0x508 };
#else
enum { Enum_ov017_021cbcc0_1816 = 0x718 };
#endif

#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_ov017_021b8468 func_ov017_021b8978
#endif

extern "C" void* func_ov017_021b8478(void* arg0);
extern "C" void* func_ov017_021b8468(void* arg0);
extern "C" void* GetBattle_ov017_021b8470(void* battleManager);
extern "C" void SetBattleSceneFlags_ov000_02160fa8(void* battleScene, int flags);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void func_ov000_0216872c(void* arg0, int arg1, int arg2);
extern "C" void __clear(void* arg0, int arg1);
extern "C" void StartBattleWithMembers_ov017_021b848c(void* battleManager, void* joinedMembers, int ownerObjectIndex, int isJoiningLate, int battleZoneId, int surpriseSide, int isStartMessageShown, int scriptedBattleId);

struct Struct_ov017_021cbcc0 {
    unsigned char unknown_0_[8];
    unsigned short unknown_8_;
};

struct Struct_ov017_021cbcc0_2 {
    unsigned char unknown_0_[4];
    unsigned short fieldMonsterId_4_;
    unsigned short battleZoneId_6_;
    unsigned int unknown_8_;
    unsigned char battleMemberMask_c_;
    signed char ownerObjectIndex_d_;
    unsigned char activeMemberMask_e_;
    unsigned char livingEnemyMask_f_;
    signed char surpriseSide_10_;
    unsigned char unknown_11_;
    signed short scriptedBattleId_12_;
};

// USA: func_ov017_021cbcc0
extern "C" ARM void func_ov017_021cbcc0(int arg0, Struct_ov017_021cbcc0_2* arg1, GameState* arg2, unsigned char* arg3) {
    unsigned short var0;
    unsigned short var1;
    unsigned int var2;
    unsigned char var3;
    unsigned char var4;
    Struct_ov017_021cbcc0* var5;
    void* var6;
    void* var7;
    void* var8 = *(void**)(arg3 + 0x3000 + Enum_ov017_021cbcc0_1816);
    var5 = (Struct_ov017_021cbcc0*)func_ov017_021b8478(var8);
    if (!var5) return;
    var6 = GetBattle_ov017_021b8470(var8);
    if (!var6) return;
    var7 = func_ov017_021b8468(var8);
    if (!var7) return;

    var0 = arg1->fieldMonsterId_4_;
    var1 = var5->unknown_8_;
    var2 = arg1->unknown_8_;
    var3 = arg1->activeMemberMask_e_;
    var4 = arg1->livingEnemyMask_f_;
    if (var0 != var1) return;

    SetBattleSceneFlags_ov000_02160fa8(var7, 0x80000000);
    int var9 = GetProtagonistObjectIndex_020100a8(arg2);
    if (!(arg1->battleMemberMask_c_ & (1 << var9))) return;

    *(unsigned char*)((char*)var6 + 0x8e48) = (unsigned char)var2;
    func_ov000_0216872c(var7, var3, var4);

    unsigned char var10[4];
    __clear(var10, 4);
    for (int var11 = 0; var11 < 4; var11++) {
        if (arg1->battleMemberMask_c_ & (1 << var11)) var10[var11] = 1;
        else var10[var11] = 0;
    }
    StartBattleWithMembers_ov017_021b848c(var8, var10, arg1->ownerObjectIndex_d_, 1, arg1->battleZoneId_6_, arg1->surpriseSide_10_, 1, arg1->scriptedBattleId_12_);
}
