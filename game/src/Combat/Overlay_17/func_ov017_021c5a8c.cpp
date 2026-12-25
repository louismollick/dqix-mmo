#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_ov017_021b8478 func_ov017_021b8988
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void);
extern "C" void func_ov017_021ca2a0(int arg0, int arg1);
extern "C" void* GetBattleJoinTable_0207d78c(void);
struct BattleJoinRecord_0207d7f4;
extern "C" struct BattleJoinRecord_0207d7f4* FindBattleJoinRecord_0207d9bc(struct BattleJoinRecord_0207d7f4* battleJoinTable, unsigned short battleId);
extern "C" void SetBattleJoinDecision_0207d7f4(void* battleJoinTable, unsigned short battleId, int memberIndex, int isJoining, int ownerObjectIndex, unsigned short battleZoneId, unsigned char surpriseSide);
extern "C" void* func_ov017_021b8478(void* arg0);
extern "C" void func_ov017_021b88d0(void* arg0, int arg1, unsigned short arg2);

// USA: func_ov017_021c5a8c
extern "C" ARM void func_ov017_021c5a8c(int arg0, int arg1) {
#if defined(jpn)
 enum {Enum_ov017_021c5a8c_1816=0x508};
#else
 enum {Enum_ov017_021c5a8c_1816=0x718};
#endif
    func_0202ae18();
    if (IsNotLocalWirelessGuest_0202c508()) {
        func_ov017_021ca2a0(arg0, (unsigned short)arg1);

        void* var0 = GetBattleJoinTable_0207d78c();
        struct BattleJoinRecord_0207d7f4* var1 = FindBattleJoinRecord_0207d9bc((struct BattleJoinRecord_0207d7f4*)var0, arg1);
        if (var1 != NULL) {
            char* var2 = (char*)var1;
            SetBattleJoinDecision_0207d7f4(var0, arg1, arg0, 1, var2[4], *(unsigned short*)(var2 + 2), *(unsigned char*)(var2 + 5));
        }

        void* var3 = (char*)GetGameResources() + 0x3000;
        void* var4 = *(void**)((char*)var3 + Enum_ov017_021c5a8c_1816);
        void* var5 = func_ov017_021b8478(var4);
        unsigned short var6 = *(unsigned short*)((char*)var5 + 8);
        if (var6 == arg1) {
            func_ov017_021b88d0(var4, arg0, arg1);
        }
    }
}
