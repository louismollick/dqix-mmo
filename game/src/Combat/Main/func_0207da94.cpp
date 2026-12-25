#include <globaldefs.h>
#include "std_library_functions.h"

extern "C" void StartJoinedBattle_0207dcf0(int battleId);
extern "C" void EndBattleAndNotifyPlayers_ov017_021c9c64(int battleId, int isFieldMonsterKept);

struct Struct_0207d798;
extern "C" void ResetBattleJoinRecord_0207d7c0(struct Struct_0207d798* record);

extern int gNoMemberJoinFlags_020e8a4c;

struct Struct_0207da94 {
    unsigned short battleId_0_;
    short unknown_2_;
    signed char ownerObjectIndex_4_;
    char unknown_5_[3];
    signed char memberJoinFlags_8_[4];
};

// USA: RemoveMemberFromBattleJoinTable_0207da94
extern "C" ARM void RemoveMemberFromBattleJoinTable_0207da94(struct Struct_0207da94* record, int memberIndex) {
    int i = 0;
    int var1 = i;
    int var2 = 1;
    int var3 = i;
    int var4 = -1;
    for (; i < 4; record++, i++) {
        signed char joinFlag = record->memberJoinFlags_8_[memberIndex];
        if (joinFlag == 0) continue;
        if (record->ownerObjectIndex_4_ < 0) {
            record->memberJoinFlags_8_[memberIndex] = (signed char)var4;
            continue;
        }
        {
            int isUndecided = (joinFlag == var4) ? var2 : var1;
            record->memberJoinFlags_8_[memberIndex] = (signed char)var3;
            if (isUndecided) {
                StartJoinedBattle_0207dcf0(record->battleId_0_);
            }
        }
        if (record->ownerObjectIndex_4_ == memberIndex) record->ownerObjectIndex_4_ = (signed char)var4;
        {
            int hasNoJoinedMember = (memcmp(record->memberJoinFlags_8_, &gNoMemberJoinFlags_020e8a4c, 4) == 0);
            if (hasNoJoinedMember) {
                EndBattleAndNotifyPlayers_ov017_021c9c64(record->battleId_0_, 0);
                ResetBattleJoinRecord_0207d7c0((struct Struct_0207d798*)record);
            }
        }
    }
}
