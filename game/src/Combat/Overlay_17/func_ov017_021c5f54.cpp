#include <globaldefs.h>
#include "GameState/GameState.h"

struct LocalWireless_0202c1a4 {
    char unknown_0_[0x1038];
    signed char protagonistObjectIndexByConsole_1038_[16];
};
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);

extern "C" void* GetBattleJoinTable_0207d78c(void);

struct BattleJoinRecord_0207d7f4 { unsigned short unknown_0_; unsigned short battleZoneId_2_; unsigned int unknown_4_; unsigned int unknown_8_; };
extern "C" BattleJoinRecord_0207d7f4* FindBattleJoinRecord_0207d9bc(BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" int IsBattleJoinRecordComplete_0207d978(BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" int func_0207da30(unsigned char* arg0, int arg1, int arg2);

extern "C" GameObject* FindFieldMonsterById_ov017_021a278c(void* gameResources, int fieldMonsterId);

extern "C" void func_ov017_021c5e28(int arg0, int arg1);

extern "C" void SetBattleJoinDecision_0207d7f4(BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId, int memberIndex, unsigned char isJoining, int ownerObjectIndex, unsigned short battleZoneId, int surpriseSide);
extern "C" void StartJoinedBattle_0207dcf0(int battleId);

struct Struct_ov017_021c5f54 {
    char unknown_0_[4];
    unsigned short unknown_4_;
    unsigned short unknown_6_;
    unsigned char unknown_8_;
    unsigned char unknown_9_;
    unsigned char unknown_a_;
};

// USA: func_ov017_021c5f54
extern "C" ARM void func_ov017_021c5f54(int arg0, Struct_ov017_021c5f54* arg1, int arg2, void* arg3, LocalWireless_0202c1a4* arg4) {
    BattleJoinRecord_0207d7f4* var0;
    if (GetOwnProtagonistObjectIndex_0202c1a4(arg4) != 0)
        return;
    var0 = (BattleJoinRecord_0207d7f4*)GetBattleJoinTable_0207d78c();
    if (arg1->unknown_9_ == 0 && arg1->unknown_a_ == 0
        && FindFieldMonsterById_ov017_021a278c(arg3, arg1->unknown_4_) == NULL
        && FindBattleJoinRecord_0207d9bc(var0, arg1->unknown_4_) == NULL) {
        ((void(*)(int, unsigned short))func_ov017_021c5e28)(arg0, arg1->unknown_4_);
        return;
    }
    if (IsBattleJoinRecordComplete_0207d978(var0, arg1->unknown_4_))
        return;
    if (func_0207da30((unsigned char*)var0, arg1->unknown_4_, arg0))
        return;
    SetBattleJoinDecision_0207d7f4(var0, arg1->unknown_4_, arg0, arg1->unknown_8_, -1, arg1->unknown_6_, 0);
    StartJoinedBattle_0207dcf0(arg1->unknown_4_);
}
