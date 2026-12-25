#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameResources.h"

extern "C" void ResetBattleManager_ov017_021b6f18(void* battleManager);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState* gameState);
extern "C" void SetTreasureMapBossFlags_ov017_021b6e70(void* request, unsigned short monsterIndex);
extern "C" void ApplyBattleRequest_ov017_021b7104(void* battleManager, void* request);
struct Queue_0201bdac_2;
struct QueueNode_0201bdac;
extern "C" void AppendToQueue_020469b4(struct Queue_0201bdac_2* queue, struct QueueNode_0201bdac* node);

struct Struct_ov017_021b8bb0 {
    unsigned char unknown_0_;
    unsigned char protagonistObjectIndex_1_;
    unsigned short monsterIndex_2_;
    unsigned short battleId_4_;
    unsigned short unknown_6_;
    int scriptedBattleId_8_;
    unsigned char unknown_c_;
    unsigned char unknown_d_;
    unsigned char unknown_e_;
    unsigned char surpriseSide_f_;
    short encounterGroupId_10_;
    unsigned char timeOfDayIndex_12_;
    unsigned char unknown_13_;
    int unknown_14_;
};

// USA: func_ov017_021b8bb0
extern "C" ARM void func_ov017_021b8bb0(int arg0) {
#if defined(jpn)
 enum {Enum_ov017_021b8bb0_1788=0x4ec, Enum_ov017_021b8bb0_1816=0x508};
#else
 enum {Enum_ov017_021b8bb0_1788=0x6fc, Enum_ov017_021b8bb0_1816=0x718};
#endif
    GameState* var0 = GameState::GetInstance();
    char* var1 = (char*)(long)((int)GetGameResources()) + 0x3000;
    struct Queue_0201bdac_2* var2 = *(struct Queue_0201bdac_2**)(var1 + Enum_ov017_021b8bb0_1788);
    struct QueueNode_0201bdac* var3 = *(struct QueueNode_0201bdac**)(var1 + Enum_ov017_021b8bb0_1816);
    ResetBattleManager_ov017_021b6f18(var3);

    struct Struct_ov017_021b8bb0 var4;
    var4.unknown_0_ = 1;
    var4.timeOfDayIndex_12_ = 2;
    var4.protagonistObjectIndex_1_ = 0;
    var4.monsterIndex_2_ = 0;
    var4.battleId_4_ = 0;
    var4.scriptedBattleId_8_ = -1;
    var4.unknown_c_ = 0;
    var4.unknown_d_ = 0;
    var4.unknown_e_ = 0;
    var4.encounterGroupId_10_ = -1;
    var4.surpriseSide_f_ = 0;
    var4.unknown_14_ = 0;

    var4.protagonistObjectIndex_1_ = GetProtagonistObjectIndex_020100a8(var0);
    var4.monsterIndex_2_ = 0xffff;
    var4.battleId_4_ = (unsigned short)(arg0 + 0x8005);
    var4.scriptedBattleId_8_ = arg0;
    SetTreasureMapBossFlags_ov017_021b6e70(&var4, var4.monsterIndex_2_);
    ApplyBattleRequest_ov017_021b7104(var3, &var4);
    AppendToQueue_020469b4(var2, var3);
}
