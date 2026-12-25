#include <globaldefs.h>

#if defined(jpn)
#define func_02032370 func_02031ea8
#endif

struct Struct_0209afd4_5 { unsigned short groupId_0_; char unknown_2_[0x4a]; };

struct Struct_ov017_021b8a34_2 { unsigned int monsterId_0_0_ : 12; unsigned int unknown_1_4_ : 20; };
struct Struct_ov017_021b8a34 { unsigned short scriptedBattleId_0_0_ : 8; unsigned short chancePercent_1_0_ : 8; };

int GetBTRandom(void);
extern "C" Struct_0209afd4_5* FindBattleEncounterGroup_0209b9e4(Struct_0209afd4_5* groups, int groupId);
extern "C" int func_02032370(int arg0);

// USA: RollScriptedBattleId_ov017_021b8a34
extern "C" ARM int RollScriptedBattleId_ov017_021b8a34(Struct_0209afd4_5* battleEncounterGroups, int groupId, int monsterId) {
    GetBTRandom();
    Struct_0209afd4_5* group = FindBattleEncounterGroup_0209b9e4(battleEncounterGroups, groupId);
    if (group != NULL) {
        int i;
        for (i = 0; i < *(unsigned char*)((char*)group + 2); i++) {
            struct Struct_ov017_021b8a34_2* monsterEntry = (struct Struct_ov017_021b8a34_2*)((char*)group + (i << 3) + 4);
            if (monsterId == (int)monsterEntry->monsterId_0_0_) {
                struct Struct_ov017_021b8a34* scriptedBattleEntry = (struct Struct_ov017_021b8a34*)((char*)group + 8 + (i << 3));
                int roll = func_02032370(0x64);
                if (roll < scriptedBattleEntry->chancePercent_1_0_) {
                    return scriptedBattleEntry->scriptedBattleId_0_0_;
                }
                break;
            }
        }
    }
    return -1;
}
