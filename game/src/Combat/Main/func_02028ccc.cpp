#include <globaldefs.h>

struct Struct_0201a300_5;
struct BattleEncounterGroupList_020287b4_2;
struct FieldMonsterList_020287b4_4;

extern "C" ARM void ResetNodeGraph_020280b0(struct Struct_0201a300_5* graph);
extern "C" ARM void ClearFieldEncounterGroups_0209bc84(void* groups);
extern "C" ARM void ResetBattleEncounterGroups_0209af34(struct BattleEncounterGroupList_020287b4_2* groups);
extern "C" ARM void ResetFieldMonsterList_0206ee60(struct FieldMonsterList_020287b4_4* fieldMonsterList);

// USA: func_02028ccc
extern "C" ARM void* func_02028ccc(void* arg0) {
    ResetNodeGraph_020280b0((struct Struct_0201a300_5*)((char*)arg0 + 0x18));
    ClearFieldEncounterGroups_0209bc84((char*)arg0 + 0x60);
    ResetBattleEncounterGroups_0209af34((struct BattleEncounterGroupList_020287b4_2*)((char*)arg0 + 0x124));
    ResetFieldMonsterList_0206ee60((struct FieldMonsterList_020287b4_4*)((char*)arg0 + 0x304));
    return arg0;
}
