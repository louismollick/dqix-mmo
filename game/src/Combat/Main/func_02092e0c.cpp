#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Memory/SafeAllocator.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/StringList.h"
struct Struct_02092e0c {
    SafeAllocator unknown_0_;
    Struct_0201099c_3 unknown_14_;
    char unknown_1c_[0x10];
    int unknown_2c_;
    short unknown_30_;
    short unknown_32_;
    char unknown_34_[3];
    unsigned char unknown_37_;
    signed char unknown_38_;
};
struct Struct_02046574_2 {
    void* unknown_0_;
    char unknown1_4_[0x998-4];
    int unknown_998_;
    char unknown_99c_[0x195b - 0x99c];
    unsigned char unknown_195b_;
    char unknown_195c_[0x19b1-0x195c];
    unsigned char unknown_19b1_;
};
struct Struct_02092e0c_2 { int unknown_0_[3]; };
extern "C" Struct_02046574_2* GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void*);
extern "C" int GetProtagonistObjectIndex_020100a8(GameState*);
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
extern "C" void InitPartyMemberNoun_020e4bf4(void*, int);
extern "C" void StartMessage_0204500c(Struct_02046574_2*, int, int, int);
extern "C" void SetMessageWindowRect_02042b98(Struct_02046574_2*, int, int, int, int);
// USA: func_02092e0c
extern "C" ARM void func_02092e0c(Struct_02092e0c* arg0) {
    if (arg0->unknown_30_ >= 0) {
        Struct_02046574_2* var0 = GetMessageWindow_020421a0();
        ClearMessageParams_02046380(var0);
        GameState* var1 = GameState::GetInstance();
        GameObject* var2 = var1->GetPartyMemberByIndex(GetProtagonistObjectIndex_020100a8(var1));
        if (var2) SetMessageString_02046574(var0, 0, var2->baseStats_->unk);
        Struct_02092e0c_2 var3;
        InitPartyMemberNoun_020e4bf4(&var3, arg0->unknown_38_);
        var0->unknown_0_ = &var3;
        StartMessage_0204500c(var0, ((int)((StringList*)(&arg0->unknown_14_))->GetString(arg0->unknown_30_)), 0, 0xe3);
        var0->unknown_998_ = 1;
        if ((arg0->unknown_37_ & 1) && (arg0->unknown_37_ & 2)) {
            var0->unknown_19b1_ = 0;
            SetMessageWindowRect_02042b98(var0, 2, 0x92, 0xfc, 0x4a);
            var0->unknown_195b_ |= 2;
        }
        arg0->unknown_30_ = -1;
        arg0->unknown_32_ = 0x78;
    }
}
