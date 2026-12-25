#include <globaldefs.h>
#include "Combat/Overlay_0/GetCombatantByID.h"
#include "GameState/GameState.h"

extern "C" int func_0208869c(unsigned char* arg0);
struct Struct_020886dc;
struct Struct_02088724;
struct Struct_0208876c;
struct Struct_020887b4;
extern "C" void SetFireFource_020886dc(struct Struct_020886dc* stats);
extern "C" void SetFrostFource_02088724(struct Struct_02088724* stats);
extern "C" void func_0208876c(struct Struct_0208876c* arg0);
extern "C" void func_020887b4(struct Struct_020887b4* arg0);
extern "C" void func_020887fc(unsigned char* arg0);
extern "C" unsigned short SelectPartyOrEnemyMessage_ov024_021da644(int combatantIndex, int partyMessageId, int enemyMessageId);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, void* combatant, int amount, int flags, int isCriticalHit, int arg6);

struct Struct_ov024_021dff3c_4 {
    unsigned int firstMessageId_0_0_ : 10;
    unsigned int secondMessageId_1_2_ : 10;
    unsigned int thirdMessageId_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};

struct Struct_ov024_021dff3c { unsigned char unknown_0_0_ : 7; unsigned char unknown_0_7_ : 1; };
struct Struct_ov024_021dff3c_2 { char unknown_0_[0xc]; void* pTarget_c_; void* pBattle_10_; };
struct Struct_ov024_021dff3c_3 {
    char unknown_0_[0x20];
    struct Struct_ov024_021dff3c_4 messageIds_20_;
    struct Struct_ov024_021dff3c_4 resultMessageIds_24_;
    char unknown_28_[0x30 - 0x28];
    short fourceType_30_;
};

// USA: ApplyFourceEffect_ov024_021dff3c
extern "C" ARM void* ApplyFourceEffect_ov024_021dff3c(struct Struct_ov024_021dff3c_2* arg0, int arg1, int arg2, struct Struct_ov024_021dff3c_3* arg3, int arg4, int arg5, unsigned char arg6) {
    GameObject* var0 = GetCombatantByID((int)arg0->pBattle_10_, arg2);
    if (!var0) return 0;
    unsigned short var1;
    if (arg3->fourceType_30_ > 0) {
        if (func_0208869c((unsigned char*)var0->currentStats_) && arg6 != 0) {
            var1 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->messageIds_20_.thirdMessageId_2_4_, arg3->resultMessageIds_24_.firstMessageId_0_0_);
            switch (arg3->fourceType_30_) {
                case 1:
                    SetFireFource_020886dc((struct Struct_020886dc*)var0->currentStats_);
                    break;
                case 2:
                    SetFrostFource_02088724((struct Struct_02088724*)var0->currentStats_);
                    break;
                case 3:
                    func_0208876c((struct Struct_0208876c*)var0->currentStats_);
                    break;
                case 4:
                    func_020887b4((struct Struct_020887b4*)var0->currentStats_);
                    break;
                case 5:
                    func_020887fc((unsigned char*)var0->currentStats_);
                    break;
            }
        } else {
            var1 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->resultMessageIds_24_.secondMessageId_1_2_, arg3->resultMessageIds_24_.thirdMessageId_2_4_);
        }
    } else {
        var1 = SelectPartyOrEnemyMessage_ov024_021da644(arg2, arg3->resultMessageIds_24_.secondMessageId_1_2_, arg3->resultMessageIds_24_.thirdMessageId_2_4_);
    }
    void* var2 = GetNextActionResult_ov000_0215e958(arg0->pBattle_10_);
    if (!var2) return 0;
    AddActionResultMessage_ov000_0215a88c(arg0->pBattle_10_, var2, var1);
    struct Struct_ov024_021dff3c* var3 = (struct Struct_ov024_021dff3c*)((char*)arg0->pTarget_c_ + 0x1c);
    SetActionResultFromCombatant_ov000_0215cd44(arg0->pBattle_10_, var2, var0, 0, 0, 0, var3->unknown_0_7_ != 0);
    return var2;
}
