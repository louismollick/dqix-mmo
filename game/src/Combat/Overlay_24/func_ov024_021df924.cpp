#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Main/BattleList.h"
#include "Memory/SafeAllocator.h"
#include "Util/Random.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_02052df8;
struct Struct_020a0720;
struct Struct_0209fffc;
struct Struct_020a0750;
struct Struct_020a0038;

struct Struct_ov024_021df924_7 {
    char unknown_0_[0x3d];
    unsigned char unknown_3d_;
};
struct Struct_ov024_021df924_8 {
    char unknown_0_[0x10];
    unsigned short unknown_10_;
};
struct Struct_ov024_021df924_9 {
    char unknown_0_[2];
    unsigned char unknown_2_[2];
    unsigned short unknown_4_[2];
};
struct Struct_ov024_021df924_10 {
    char unknown_0_[4];
    unsigned int unknown_4_0_ : 10;
    unsigned int unknown_5_2_ : 22;
};
struct Struct_ov024_021df924_11 : GameObject {
    char unknown_13c_[8];
#if defined(jpn)
    union {
        Struct_ov024_021df924_8* pMonsterData_144_;
        Struct_ov024_021df924_10* pPartyMemberData_150_;
    };
    Struct_ov024_021df924_9* pMonsterBattleData_148_;
#else
    Struct_ov024_021df924_8* pMonsterData_144_;
    Struct_ov024_021df924_9* pMonsterBattleData_148_;
    char unknown_14c_[4];
    Struct_ov024_021df924_10* pPartyMemberData_150_;
#endif
};
struct Struct_ov024_021df924_12 {
    char unknown_0_[4];
    short unknown_4_;
};
struct Struct_ov024_021df924_13 {
    char unknown_0_[0x1c];
    unsigned char unknown_1c_0_ : 7;
    unsigned char unknown_1c_7_ : 1;
};
struct Struct_ov024_021df924 {
    char unknown_0_[0x8e4a];
    short unknown_8e4a_;
};
struct Struct_ov024_021df924_2 {
    int unknown_0_;
    Struct_ov024_021df924_12* unknown_4_;
    int unknown_8_;
    Struct_ov024_021df924_13* unknown_c_;
    Struct_ov024_021df924* unknown_10_;
};
struct Struct_ov024_021df924_3 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 10;
    unsigned int unknown_2_4_ : 10;
    unsigned int unknown_3_6_ : 2;
};
struct Struct_ov024_021df924_4 {
    char unknown_0_[0x20];
    Struct_ov024_021df924_3 unknown_20_;
    Struct_ov024_021df924_3 unknown_24_;
};
struct Struct_ov024_021df924_5 {
    unsigned int unknown_0_0_ : 10;
    unsigned int unknown_1_2_ : 1;
    unsigned int unknown_1_3_ : 7;
    unsigned int unknown_2_2_ : 7;
    unsigned int unknown_3_1_ : 7;
};
struct Struct_ov024_021df924_6 {
    SafeAllocator unknown_0_;
    char unknown_14_[0x2c - sizeof(SafeAllocator)];
    void* unknown_2c_;
    char unknown_30_[8];
};

extern float data_ov024_021fe860[];

extern "C" GameObject* GetEnemyByID_ov000_021536f8(int battle, int index);
extern "C" void* func_0202ae18(void);
extern "C" int IsNotLocalWirelessGuest_0202c508(void* wireless);
extern "C" int IsProtagonistOrProtagonistCompanion_ov000_0215fd24(int unused, int index);
extern "C" unsigned short* GetZone3D_02012fe4(void);
static inline int inline_ov024_021df924() { return *GetZone3D_02012fe4(); }
extern "C" int func_ov024_021df71c(Struct_ov024_021df924_11* arg0, unsigned short arg1, int arg2, unsigned short* arg3, unsigned short* arg4, unsigned short* arg5);
extern "C" short GetEquippedItem_02052df8(Struct_02052df8* gameObject, int slot);
extern "C" void* GetBattleScene_ov000_02160130();
extern "C" char* GetBattleUI_ov000_02160f08(void* battleScene);
extern "C" void* InitItemTable_020de824(void* itemTable);
extern "C" void ResetItemContext_0207cbe8(char* itemContext);
extern "C" void func_ov000_0215fa70(void*, short, short, short);
extern "C" int AddItemToPartyMember_0207ccf0(void* itemContext, int itemId, int count, int memberIndex, int isBagAllowed, int isOverflowToHeldItems, int arg6);
extern "C" int GetDefeatedMonsterListEntries_020ac020(void* arg0, short* monsterIds, int* entries, int count);
extern "C" void SetDefeatedMonsterListEntries_020abe84(void* arg0, short* monsterIds, Struct_ov024_021df924_5* entries, int count);
extern "C" void GetBattleRecords_020ac4c0(void* records);
extern "C" void func_020a0720(Struct_020a0720* arg0, unsigned int arg1);
extern "C" void func_0209fffc(Struct_0209fffc* arg0, unsigned int arg1);
extern "C" void func_020a0750(Struct_020a0750* arg0, unsigned int arg1);
extern "C" void func_020a0038(Struct_020a0038* arg0, unsigned int arg1);
extern "C" void SetBattleRecords_020ac494(void* records);
extern "C" void* GetNextActionResult_ov000_0215e958(void* battle);
extern "C" void AddActionResultMessage_ov000_0215a88c(void* battle, void* result, int messageId);
extern "C" void SetActionResultFromCombatant_ov000_0215cd44(void* battle, void* result, GameObject* combatant, int amount, int flags, int isCriticalHit, int arg6);

// USA: func_ov024_021df924
extern "C" ARM void* func_ov024_021df924(Struct_ov024_021df924_2* arg0, short arg1, int arg2, Struct_ov024_021df924_4* arg3) {
    Struct_ov024_021df924_11* var0 = (Struct_ov024_021df924_11*)GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), arg1);
    if (!var0) return 0;
    Struct_ov024_021df924_11* var1 = (Struct_ov024_021df924_11*)GetEnemyByID_ov000_021536f8((int)arg0->unknown_10_, arg2);
    if (!var1) return 0;
    Struct_ov024_021df924_9* var2 = var1->pMonsterBattleData_148_;
    if (!var2) return 0;
    int var3 = 0;
    unsigned char* var4;
    unsigned short* var5;
    var4 = var2->unknown_2_;
    var5 = var2->unknown_4_;
    short var6 = (unsigned short)var0->pPartyMemberData_150_->unknown_4_0_;
    Random* var7 = (Random*)arg0->unknown_10_;
    float var8[2];
    var8[0] = NextRandomFloatBetween(var7, 0.0f, 100.0f);
    var8[1] = NextRandomFloatBetween(var7, 0.0f, 100.0f);
    int var9 = 0;
    unsigned short var10;
    unsigned short var11;
    unsigned short var12;
    Struct_ov024_021df924_5 var13;
    int var15;
    for (var15 = 0; var15 < 2; var15++, var4++, var5++) {
        if (*var4 == 0) continue;
        var10 = 0;
        var11 = 0;
        var12 = 0;
        int var16 = 0;
        void* var17 = func_0202ae18();
        if (arg0->unknown_10_->unknown_8e4a_ == 0 && IsNotLocalWirelessGuest_0202c508(var17) && IsProtagonistOrProtagonistCompanion_ov000_0215fd24((int)arg0->unknown_10_, arg1)) {
            var16 = func_ov024_021df71c(var1, inline_ov024_021df924(), var15 != 0, &var10, &var12, &var11);
        }
        if (((Struct_ov024_021df924_7*)var1->currentStats_)->unknown_3d_ != 0 && !var16) continue;
        if (data_ov024_021fe860[*var4] > 0.0f) var9 = 1;
        float var18 = 2.0f * (100.0f * data_ov024_021fe860[*var4]);
        float var19 = 6.0f * (100.0f * data_ov024_021fe860[*var4]);
        if (GetEquippedItem_02052df8((Struct_02052df8*)var0, 9) == 0x467f) {
            var18 = 2.0f * var18;
            var19 = 2.0f * var19;
        }
        if (var18 > 50.0f) var18 = 50.0f;
        if (var19 > 50.0f) var19 = 50.0f;
        if (var6 > 0x33) {
            if (var6 >= 999) var18 = var19;
            else var18 = var18 + (float)(var6 - 0x33) * ((var19 - var18) / 948.0f);
        }
        if (!(var8[var15] < var18)) continue;
        arg0->unknown_4_->unknown_4_ = *var5;
        var3 = 1;
        ((Struct_ov024_021df924_7*)var1->currentStats_)->unknown_3d_ = var15 + 1;
        if (IsProtagonistOrProtagonistCompanion_ov000_0215fd24((int)arg0->unknown_10_, arg1)) {
            char* var20 = GetBattleUI_ov000_02160f08(GetBattleScene_ov000_02160130());
            char* var21 = var20 + 0xd0;
            char* var22 = var20 + 0xe8;
            Struct_ov024_021df924_6 var14;
            InitItemTable_020de824(var14.unknown_14_);
            ResetItemContext_0207cbe8((char*)&var14);
            ResetItemContext_0207cbe8((char*)&var14);
            if (var16) {
                arg0->unknown_4_->unknown_4_ = var10;
                func_ov000_0215fa70(arg0->unknown_10_, var11, var12, var10);
                var14.unknown_2c_ = var21;
            } else {
                var14.unknown_2c_ = var22;
                AddItemToPartyMember_0207ccf0(&var14, arg0->unknown_4_->unknown_4_, 1, arg1, 1, 0, 0);
                var13.unknown_0_0_ = 0;
                var13.unknown_1_2_ = 0;
                var13.unknown_1_3_ = 0;
                var13.unknown_2_2_ = 0;
                if (var1->pMonsterData_144_) {
                    short var23 = var1->pMonsterData_144_->unknown_10_;
                    if (GetDefeatedMonsterListEntries_020ac020(0, &var23, (int*)&var13, 1)) {
                        if (var15 == 0) {
                            unsigned int var24 = var13.unknown_1_3_ + 1;
                            if (var24 > 99) var24 = 99;
                            var13.unknown_1_3_ = var24;
                        }
                        if (var15 == 1) {
                            unsigned int var25 = var13.unknown_2_2_ + 1;
                            if (var25 > 99) var25 = 99;
                            var13.unknown_2_2_ = var25;
                        }
                        SetDefeatedMonsterListEntries_020abe84(0, &var23, &var13, 1);
                    }
                }
            }
        }
        break;
    }
    char var26[0xb0];
    GetBattleRecords_020ac4c0(var26);
    char* var27 = var26 + 0x68;
    func_020a0720((Struct_020a0720*)var26, 1);
    func_0209fffc((Struct_0209fffc*)var27, 1);
    unsigned short var28;
    if (var3) {
        func_020a0750((Struct_020a0750*)var26, 1);
        func_020a0038((Struct_020a0038*)var27, 1);
        var28 = arg3->unknown_24_.unknown_0_0_;
    } else if (!var9) {
        var28 = 0x25a;
    } else {
        var28 = arg3->unknown_24_.unknown_2_4_;
    }
    SetBattleRecords_020ac494(var26);
    void* var29 = GetNextActionResult_ov000_0215e958(arg0->unknown_10_);
    if (!var29) return 0;
    if (var28) AddActionResultMessage_ov000_0215a88c(arg0->unknown_10_, var29, var28);
    SetActionResultFromCombatant_ov000_0215cd44(arg0->unknown_10_, var29, var1, 0, 0, 0, arg0->unknown_c_->unknown_1c_7_ != 0);
    return var29;
}
