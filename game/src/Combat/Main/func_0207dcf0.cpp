#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

struct BattleJoinRecord_0207d7f4 { unsigned short unknown_0_; unsigned short battleZoneId_2_; unsigned int unknown_4_; unsigned int unknown_8_; };
extern "C" int IsBattleJoinRecordComplete_0207d978(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" struct BattleJoinRecord_0207d7f4* FindBattleJoinRecord_0207d9bc(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" void* func_ov017_021b8478(void* arg0);
extern "C" void* GetBattle_ov017_021b8470(void* battleManager);
extern "C" void StartBattleWithMembers_ov017_021b848c(unsigned char* battleManager, signed char* joinedMembers, int ownerObjectIndex, int isJoiningLate, unsigned short battleZoneId, signed char surpriseSide, int isStartMessageShown, int scriptedBattleId);

struct Struct_0207dcf0 {
    unsigned short battleId_0_;
    unsigned short battleZoneId_2_;
    unsigned char memberJoinFlags_4_[4];
    unsigned char ownerObjectIndex_8_;
    unsigned char unknown_9_;
    short scriptedBattleId_a_;
};
extern "C" void func_ov017_021c60a4(struct Struct_0207dcf0* arg0);

extern int gBattleJoinTable_02108ea8;

#if defined(jpn)
enum { Enum_0207dcf0_14104 = 0x3508 };
#else
enum { Enum_0207dcf0_14104 = 0x3718 };
#endif

// USA: StartJoinedBattle_0207dcf0
extern "C" ARM void StartJoinedBattle_0207dcf0(unsigned short battleId) {
    struct BattleJoinRecord_0207d7f4* battleJoinTable = (struct BattleJoinRecord_0207d7f4*)&gBattleJoinTable_02108ea8;
    if (!IsBattleJoinRecordComplete_0207d978(battleJoinTable, battleId)) return;

    struct BattleJoinRecord_0207d7f4* record = FindBattleJoinRecord_0207d9bc(battleJoinTable, battleId);
    if (!record) return;

    unsigned char* battleManager = *(unsigned char**)((char*)GetGameResources() + Enum_0207dcf0_14104);
    void* battleSetup = func_ov017_021b8478(battleManager);
    GetBattle_ov017_021b8470(battleManager);

    if (((signed char*)record)[8] != 0) {
        StartBattleWithMembers_ov017_021b848c(
            battleManager,
            (signed char*)record + 8,
            ((signed char*)record)[4],
            0,
            record->battleZoneId_2_,
            ((signed char*)record)[5],
            1,
            *(int*)((char*)battleSetup + 0xc)
        );
    }

    struct Struct_0207dcf0 battleStartNotice;
    battleStartNotice.battleId_0_ = battleId;
    battleStartNotice.ownerObjectIndex_8_ = ((signed char*)record)[4];
    battleStartNotice.memberJoinFlags_4_[0] = ((signed char*)record)[8];
    battleStartNotice.memberJoinFlags_4_[1] = ((signed char*)record)[9];
    battleStartNotice.memberJoinFlags_4_[2] = ((signed char*)record)[0xa];
    battleStartNotice.memberJoinFlags_4_[3] = ((signed char*)record)[0xb];
    battleStartNotice.battleZoneId_2_ = record->battleZoneId_2_;
    battleStartNotice.unknown_9_ = ((unsigned char*)record)[5];
    battleStartNotice.scriptedBattleId_a_ = -1;
    if (((signed char*)record)[4] == 0) {
        battleStartNotice.scriptedBattleId_a_ = (short)*(int*)((char*)battleSetup + 0xc);
    }
    func_ov017_021c60a4(&battleStartNotice);
}
