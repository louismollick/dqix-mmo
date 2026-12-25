#include <globaldefs.h>
#include "Resource/GameResources.h"

struct BattleAction_ov000_0215440c_2;
struct ActionActor_ov000_02160094;

extern "C" struct ActionActor_ov000_02160094* GetActionActor_ov000_02160094(struct BattleAction_ov000_0215440c_2* action, int index);
extern "C" int GetCombatantAppearanceFlags_ov017_02191b58(void*, int);
typedef int (*Type_ov025_021e8670)(void*, int);
extern "C" void SetPartyMemberPolygonID_ov017_0219230c(void* gameResources, int memberIndex, int polygonID);
extern "C" void RestorePartyMemberPolygonIDs_ov017_02192400(void* gameResources, int memberIndex);

// USA: func_ov025_021e8670
extern "C" ARM int func_ov025_021e8670(void* arg0, struct BattleAction_ov000_0215440c_2* arg1) {
    void* var0 = GetGameResources();
    struct ActionActor_ov000_02160094* var1 = GetActionActor_ov000_02160094(arg1, 0);
    int var2 = *(unsigned short*)((char*)var1 + 0x20);
    int var3 = (var2 >= 0 && var2 <= 3);
    if (var3 && (((Type_ov025_021e8670)&GetCombatantAppearanceFlags_ov017_02191b58)(var0, var2) & 2)) {
        SetPartyMemberPolygonID_ov017_0219230c(var0, var2, 8);
        return 1;
    }
    RestorePartyMemberPolygonIDs_ov017_02192400(var0, var2);
    return 1;
}
