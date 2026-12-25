#include <globaldefs.h>

struct Struct_0207d798 {
    short unknown_0_;
    unsigned short unknown_2_;
    char unknown_4_;
    char unknown_5_;
    char unknown_6_[2];
    char unknown_8_;
    char unknown_9_;
    char unknown_a_;
    char unknown_b_;
};
extern "C" void ResetBattleJoinRecord_0207d7c0(struct Struct_0207d798* record);

// USA: ConstructBattleJoinTable_0207ddf0
extern "C" ARM struct Struct_0207d798* ConstructBattleJoinTable_0207ddf0(struct Struct_0207d798* battleJoinTable) {
    ResetBattleJoinRecord_0207d7c0(&battleJoinTable[0]);
    ResetBattleJoinRecord_0207d7c0(&battleJoinTable[1]);
    ResetBattleJoinRecord_0207d7c0(&battleJoinTable[2]);
    ResetBattleJoinRecord_0207d7c0(&battleJoinTable[3]);
    return battleJoinTable;
}
