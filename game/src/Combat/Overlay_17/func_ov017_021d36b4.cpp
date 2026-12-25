#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Graphics/Vector.h"

struct LocalWireless_0202c1a4;

struct Struct_ov017_021d36b4 {
    char unknown_0_[4];
    unsigned char unknown_4_;
    unsigned char unknown_5_;
    unsigned short unknown_6_;
    Vector3s unknown_8_;
};

struct Struct_ov017_021d36b4_2 {
    unsigned short unknown_0_;
    Vector3s unknown_2_;
};

extern "C" void* GetPitfallZoneIdAndPosition_020120a0(char* gameState, unsigned int diggerObjectIndex);
extern "C" int IsNotLocalWirelessGuest_0202c508(struct LocalWireless_0202c1a4* wireless);
extern "C" void SendPitfallEvent_ov017_021d360c(int eventKind, unsigned char diggerObjectIndex, int zoneIdOrObjectIndex, Vector3s pitPosition);
extern "C" GameObject* FindFieldMonsterById_0200ffe0(GameState* gameState, int fieldMonsterId);
extern "C" void func_02034044(unsigned char* arg0, int arg1);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" unsigned char IsOnLadder_02039d7c(char* object);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);

// USA: func_ov017_021d36b4
extern "C" ARM void func_ov017_021d36b4(int arg0, struct Struct_ov017_021d36b4* arg1, GameState* arg2, int arg3,
                                        struct LocalWireless_0202c1a4* arg4) {
    struct Struct_ov017_021d36b4_2* var0 = (struct Struct_ov017_021d36b4_2*)GetPitfallZoneIdAndPosition_020120a0((char*)arg2, arg1->unknown_5_);
    if (var0 == 0) return;

    if (arg1->unknown_4_ == 0) {
        if (IsNotLocalWirelessGuest_0202c508(arg4)) {
            var0->unknown_0_ = arg1->unknown_6_;
            Vector3fix16Copy(&var0->unknown_2_, &arg1->unknown_8_);
            SendPitfallEvent_ov017_021d360c(arg1->unknown_4_, arg1->unknown_5_, arg1->unknown_6_, arg1->unknown_8_);
        } else if (arg0 == 0) {
            var0->unknown_0_ = arg1->unknown_6_;
            Vector3fix16Copy(&var0->unknown_2_, &arg1->unknown_8_);
        }
    } else if (arg1->unknown_4_ == 1) {
        int var1 = arg1->unknown_6_ <= 3;
        if (!var1) {
            GameObject* var2 = FindFieldMonsterById_0200ffe0(arg2, arg1->unknown_6_ - 4);
            if (var2 == 0) return;
            arg1->unknown_6_ = var2->obj3D_.unknown_4_;
        }
        GameObject* var3 = arg2->GetMaybeWanderingMonsterByIndex(arg1->unknown_6_);
        GameObject* var4 = arg2->GetPartyMemberByIndex(arg1->unknown_6_);
        if (var3 == 0) return;

        if (IsNotLocalWirelessGuest_0202c508(arg4)) {
            if (var0->unknown_0_ == 0) return;
            int var5 = 0;
            if (var3->obj3D_.unknown_4_ >= 0 && var3->obj3D_.unknown_4_ <= 3) var5 = 1;
            if (!var5) {
                func_02034044((unsigned char*)var3, 5000);
                if (var4 != 0) EnablePlayerControl_020397c0(var4);
            }
            var0->unknown_0_ = 0;
            SendPitfallEvent_ov017_021d360c(arg1->unknown_4_, arg1->unknown_5_, arg1->unknown_6_, arg1->unknown_8_);
        } else if (arg0 == 0) {
            short var6;
            int var7 = 0;
            var6 = var3->obj3D_.unknown_4_;
            if (var6 >= 0 && var6 <= 3) var7 = 1;
            if (var7) {
                if (var6 == GetOwnProtagonistObjectIndex_0202c1a4(arg4) && var4 != 0 && IsOnLadder_02039d7c((char*)var4) == 0) {
                    func_02034044((unsigned char*)var3, 5000);
                    if (var4 != 0) EnablePlayerControl_020397c0(var4);
                }
            } else {
                func_02034044((unsigned char*)var3, 5000);
                if (var4 != 0) EnablePlayerControl_020397c0(var4);
            }
            var0->unknown_0_ = 0;
        }
    }
}
