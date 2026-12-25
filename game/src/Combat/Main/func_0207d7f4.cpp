#include <globaldefs.h>
#include "GameState/GameState.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202b2f0;
struct Struct_0207d798;

struct BattleJoinRecord_0207d7f4 {
    unsigned short unknown_0_;
    unsigned short battleZoneId_2_;
    signed char unknown_4_;
    unsigned char unknown_5_;
    char unknown_6_[2];
    signed char unknown_8_[4];
};

extern "C" void* func_0207d9f4(unsigned char* arg0, int arg1);
extern "C" void ResetBattleJoinRecord_0207d7c0(struct Struct_0207d798* record);
extern "C" struct BattleJoinRecord_0207d7f4* FindBattleJoinRecord_0207d9bc(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessPlayerJoined_0202c1c0(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
extern "C" int IsBattleJoinRecordComplete_0207d978(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" GameObject* GetCompanionByIndex_0200ff58(GameState* gameState, int index);
extern "C" int GetLeaderObjectIndex_020546a8(void* companion);

// USA: SetBattleJoinDecision_0207d7f4
extern "C" ARM int SetBattleJoinDecision_0207d7f4(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId, int memberIndex, int isJoining,
                      signed char ownerObjectIndex, unsigned short battleZoneId, unsigned char surpriseSide) {
    signed char joinFlag;
    GameState* gameState = GameState::GetInstance();
    struct BattleJoinRecord_0207d7f4* record;
    struct LocalWireless_0202b2f0* wireless;
    GameObject* companion;
    int i;

    if (isJoining != 0) {
        record = (struct BattleJoinRecord_0207d7f4*)func_0207d9f4((unsigned char*)battleJoinTable, memberIndex);
        if (record != NULL && record->unknown_0_ != battleId) {
            ResetBattleJoinRecord_0207d7c0((struct Struct_0207d798*)record);
        }
    }
    record = FindBattleJoinRecord_0207d9bc(battleJoinTable, battleId);
    if (record == NULL) {
        record = FindBattleJoinRecord_0207d9bc(battleJoinTable, 0);
        if (record == NULL) return 0;
        ResetBattleJoinRecord_0207d7c0((struct Struct_0207d798*)record);
        record->unknown_0_ = battleId;
        wireless = (struct LocalWireless_0202b2f0*)func_0202ae18();
        for (i = 0; i < 4; i++) {
            if (!IsLocalWirelessPlayerJoined_0202c1c0(wireless, i) || gameState->GetPartyMemberByIndex(i) == NULL)
                record->unknown_8_[i] = 0;
        }
    } else if (gameState->GetGameObjectByIndex(memberIndex) == NULL) {
        record->unknown_8_[memberIndex] = 0;
        return IsBattleJoinRecordComplete_0207d978(battleJoinTable, battleId);
    }
    joinFlag = (signed char)isJoining;
    record->unknown_8_[memberIndex] = joinFlag;
    for (i = 0; i < 4; i++) {
        companion = GetCompanionByIndex_0200ff58(gameState, i);
        if (companion != NULL && GetLeaderObjectIndex_020546a8(companion) == memberIndex)
            record->unknown_8_[i] = joinFlag;
    }
    if (isJoining != 0 && record->unknown_4_ < 0 && ownerObjectIndex >= 0) {
        record->unknown_4_ = ownerObjectIndex;
        record->battleZoneId_2_ = battleZoneId;
        record->unknown_5_ = surpriseSide;
    }
    return IsBattleJoinRecordComplete_0207d978(battleJoinTable, battleId);
}
