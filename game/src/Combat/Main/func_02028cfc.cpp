#include <globaldefs.h>

struct Struct_0201a300_5;
struct BattleEncounterGroupList_020287b4_2;
struct Struct_02028cfc;

extern "C" ARM void ResetNodeGraph_020280b0(struct Struct_0201a300_5* graph);
extern "C" ARM void ClearFieldEncounterGroups_0209bc84(void* groups);
extern "C" ARM void ResetBattleEncounterGroups_0209af34(struct BattleEncounterGroupList_020287b4_2* groups);
extern "C" ARM void func_0206ee70(struct Struct_02028cfc* arg0);

// USA: func_02028cfc
extern "C" ARM void* func_02028cfc(void* arg0) {
    func_0206ee70((struct Struct_02028cfc*)((char*)arg0 + 0x304));
    ResetBattleEncounterGroups_0209af34((struct BattleEncounterGroupList_020287b4_2*)((char*)arg0 + 0x124));
    ClearFieldEncounterGroups_0209bc84((char*)arg0 + 0x60);
    ResetNodeGraph_020280b0((struct Struct_0201a300_5*)((char*)arg0 + 0x18));
    return arg0;
}
