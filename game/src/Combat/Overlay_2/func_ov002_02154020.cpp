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
extern "C" int RestorePartyMemberHP_ov002_021548c4(char *actionContext, int memberIndex, int amount, unsigned char *outResult);
extern "C" int func_ov002_021549c8(char *arg0, int arg1, int arg2, unsigned char *arg3);
extern "C" void QueuePartyMemberStatusPacket_ov017_021c9e00(int memberIndex, int updateDeathState, int recalculateStats, int redrawPanels);

// USA: func_ov002_02154020
extern "C" ARM int func_ov002_02154020(char *arg0, char *arg1, char *arg2) {
    if (arg1 == 0) return 0;
    if (arg2 == 0) return 0;
    Party_02048150 *var0 = (Party_02048150 *) GetParty_02010828(GameState::GetInstance());
    int *var1                       = func_0202ae18();
    int var2                   = 0;
    char *var3                  = arg1 + 8;
    char *var4                 = arg1 + 0x20;
    for (int var5 = 0; var5 < 4; var5++) {
        func_ov002_02153e90(var3 + var5 * 6);
        func_ov002_02153e90(var4 + var5 * 6);
    }
    for (int var6 = 0; var6 < *(unsigned char *) (arg1 + 3); var6++) {
        unsigned char *var7 = (unsigned char *) (var3 + var6 * 6);
        unsigned char *var8 = (unsigned char *) (var4 + var6 * 6);
        int var9           = *(signed char *) (arg1 + 4 + var6);
        if (!IsInParty_02086ef0(var0, var9)) {
            var7[4] = 1;
            var8[4] = 1;
        }
        if (!ArePartyMembersInSameZone_ov002_02154a6c(arg0, var9, *(signed char *) (arg1 + 2))) {
            var7[0] = 1;
            continue;
        }
        if (IsPartyMemberInBattle_ov002_02154b94(arg0, var9)) {
            var7[0] = 2;
            continue;
        }
        if (!HasPartyMemberHP_ov002_02154a34(arg0, var9)) continue;
        void *var10 = FindActionDamageData_02079ee0(*(void **) arg0, (*(unsigned int *) (arg2 + 8) << 10) >> 24);
        if (var10 == 0) continue;
        int var11 = RollFieldRestoreAmount_ov002_021538e4(arg0, arg2, var10, *(signed char *) (arg1 + 2));
        if (var7[4]) {
            *(short *) (var7 + 2) = var11;
            var7[0]               = 3;
        } else {
            *(short *) (var7 + 2) = RestorePartyMemberHP_ov002_021548c4(arg0, var9, var11, var7);
        }
        if (var8[4]) {
            *(short *) (var8 + 2) = 1;
            var8[0]               = 3;
        } else {
            *(short *) (var8 + 2) = func_ov002_021549c8(arg0, var9, 2, var8);
        }
        if (var7[0] == 0 && var8[0] == 0) continue;
        if (IsLocalWirelessOn_0202b7d8(var1) && IsInParty_02086ef0(var0, var9)) {
            QueuePartyMemberStatusPacket_ov017_021c9e00(var9, 0, 0, 1);
        }
        var2 = 1;
    }
    return var2;
}
