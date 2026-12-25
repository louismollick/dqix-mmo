#include <globaldefs.h>

struct Struct_0209ad40_3 { char unknown_0_[0x4c]; };

// USA: GetBattleEncounterGroupByIndex_0209b9c0
extern "C" ARM struct Struct_0209ad40_3* GetBattleEncounterGroupByIndex_0209b9c0(struct Struct_0209ad40_3 *groups, int index) {
    if (index < 0 || index >= 6) return NULL;
    return &groups[index];
}
