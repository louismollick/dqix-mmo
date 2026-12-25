#include <globaldefs.h>

struct Struct_0209b8d4 {
    unsigned int monsterId_0_0_ : 12;
    unsigned int unknown_1_4_ : 20;
    unsigned int unknown_4_;
};
struct Struct_0209afd4_6 {
    unsigned short groupId_0_;
    unsigned short unknown_2_;
    struct Struct_0209b8d4 fieldMonsters_4_[6];
    unsigned char unknown_34_[0x18];
};

// USA: FindBattleEncounterFieldMonster_0209b8d4
extern "C" ARM struct Struct_0209b8d4* FindBattleEncounterFieldMonster_0209b8d4(struct Struct_0209afd4_6* groups, int monsterId, int groupId, int* outGroupIndex) {
    int i, j;
    for (i = 0; i < 6; i++) {
        if (groupId == groups[i].groupId_0_) {
            *outGroupIndex = i;
            for (j = 0; j < 6; j++) {
                if (monsterId == (int)groups[i].fieldMonsters_4_[j].monsterId_0_0_) {
                    return &groups[i].fieldMonsters_4_[j];
                }
            }
        }
    }
    return NULL;
}
