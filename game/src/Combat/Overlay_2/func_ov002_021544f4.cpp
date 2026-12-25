#include "GameState/GameState.h"
#include <globaldefs.h>

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Party_02048150;

extern "C" void *GetParty_02010828(GameState *gameState);
extern "C" int *func_0202ae18();
extern "C" int IsInParty_02086ef0(Party_02048150 *party, int objectIndex);
extern "C" int IsPartyMemberInBattle_ov002_02154b94(void *arg0, int memberIndex);
extern "C" int HasPartyMemberHP_ov002_02154a34(void *actionContext, int memberIndex);
extern "C" void *FindActionDamageData_02079ee0(void *actionTables, int damageId);
extern "C" int IsLocalWirelessOn_0202b7d8(int *wireless);
extern "C" void func_ov002_02153e90(char *arg0);
extern "C" int ArePartyMembersInSameZone_ov002_02154a6c(char *arg0, int targetIndex, int casterIndex);
extern "C" int RollFieldRestoreAmount_ov002_021538e4(char *actionContext, char *actionData, void *damageData, int casterIndex);
extern "C" int func_ov002_02154944(char *arg0, int arg1, int arg2, unsigned char *arg3);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

// USA: func_ov002_021544f4
extern "C" ARM int func_ov002_021544f4(char *arg0, char *arg1, char *arg2, int arg3) {
    if (arg1 == 0) return 0;
    if (arg2 == 0) return 0;
    Party_02048150 *var0 = (Party_02048150 *) GetParty_02010828(GameState::GetInstance());
    int *var1                       = func_0202ae18();
    int var2                   = 0;
    char *var3                = arg1 + 8;
    if (arg3) var3 = arg1 + 0x20;
    for (int var4 = 0; var4 < 4; var4++) {
        func_ov002_02153e90(var3 + var4 * 6);
    }
    for (int var5 = 0; var5 < *(unsigned char *) (arg1 + 3); var5++) {
        unsigned char *var6 = (unsigned char *) (var3 + var5 * 6);
        int var7           = *(signed char *) (arg1 + 4 + var5);
        if (!IsInParty_02086ef0(var0, var7)) var6[4] = 1;
        if (!ArePartyMembersInSameZone_ov002_02154a6c(arg0, var7, *(signed char *) (arg1 + 2))) {
            var6[0] = 1;
            continue;
        }
        if (IsPartyMemberInBattle_ov002_02154b94(arg0, var7)) {
            var6[0] = 2;
            continue;
        }
        if (!HasPartyMemberHP_ov002_02154a34(arg0, var7)) continue;
        int var8;
        if (*(short *) arg1 == 411) {
            var8 = 999;
        } else {
            void *var9 = FindActionDamageData_02079ee0(*(void **) arg0, (*(unsigned int *) (arg2 + 8) << 10) >> 24);
            if (var9 == 0) continue;
            var8 = RollFieldRestoreAmount_ov002_021538e4(arg0, arg2, var9, *(signed char *) (arg1 + 2));
        }
        if (var6[4]) {
            *(short *) (var6 + 2) = var8;
            var6[0]               = 3;
        } else {
            *(short *) (var6 + 2) = func_ov002_02154944(arg0, var7, var8, var6);
        }
        if (var6[0] == 0) continue;
        if (IsLocalWirelessOn_0202b7d8(var1) && IsInParty_02086ef0(var0, var7)) {
            QueuePartyMemberStatusPacket_ov017_021c9e00(var7, 0, 0, 1);
        }
        var2 = 1;
    }
    return var2;
}
