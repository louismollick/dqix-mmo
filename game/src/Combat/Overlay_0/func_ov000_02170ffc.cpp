#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/StringList.h"

#if defined(jpn)
#define func_02053c6c func_02054fe4
#endif

struct Struct_ov000_02170ffc_2 {
#if defined(jpn)
    char unknown_0_[0x8b4];
#else
    char unknown1_0_[0x94c];
#endif
    int unknown_94c_;
};

struct Struct_0201099c_3;
extern "C" struct Struct_ov000_02170ffc_2* func_02053c6c(unsigned char* arg0);

struct Struct_0203c108_3 {
    char unknown_0_[0x14];
    short unknown_14_;
};
extern "C" void SetSpriteText_0203c108(struct Struct_0203c108_3* spriteText, char* text);

extern "C" void __clear(void* arg0, int arg1);

struct Struct_ov000_02170ffc {
    char unknown_0_[4];
    struct Struct_0201099c_3* pStringList_4_;
    char unknown_8_[0x24 - 0x8];
    unsigned char flags_24_;
    char unknown_25_[0x4c - 0x25];
    int memberIndex_4c_;
    struct Struct_0203c108_3 commandText_50_;
#if defined(jpn)
    char unknown_66_[0xc7 - 0x66];
#else
    char unknown1_66_[0x87 - 0x66];
#endif
    unsigned char isInParty_87_;
};

extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int* panel);
#if defined(jpn)
extern "C" int PickIncapacitatedPanelStatusText_ov000_02171a74(struct Struct_ov000_02170ffc* panel);
#else
extern "C" int PickIncapacitatedPanelStatusText_ov000_02171a74(struct Struct_ov000_02170ffc* panel, char* statusText);
#endif

// USA: func_ov000_02170ffc
extern "C" ARM void func_ov000_02170ffc(struct Struct_ov000_02170ffc* arg0) {
#if !defined(jpn)
    char var0[0x80];
#endif
    if (arg0->flags_24_ & 2) {
        return;
    }
    if (arg0->isInParty_87_ == 0) {
        return;
    }
    if (IsPanelMemberIncapacitated_ov000_021719f8((int*)arg0)) {
#if defined(jpn)
        int var1 = PickIncapacitatedPanelStatusText_ov000_02171a74(arg0);
        struct Struct_0201099c_3* var2 = arg0->pStringList_4_;
        if (var2 != NULL && var1 >= 0) {
            SetSpriteText_0203c108(&arg0->commandText_50_, (char*)((int)((StringList*)(var2))->GetString(var1)));
            return;
        }
#else
        __clear(var0, sizeof(var0));
        if (PickIncapacitatedPanelStatusText_ov000_02171a74(arg0, var0) >= 0) {
            SetSpriteText_0203c108(&arg0->commandText_50_, var0);
            return;
        }
#endif
    }
    short var3 = 0x753e;
    GameObject* var4 = GameState::GetInstance()->GetPartyMemberByIndex(arg0->memberIndex_4c_);
    if (var4 == NULL) {
        return;
    }
    struct Struct_ov000_02170ffc_2* var5 = func_02053c6c((unsigned char*)var4);
    var3 += (signed char)var5->unknown_94c_;
    SetSpriteText_0203c108(&arg0->commandText_50_, (char*)((int)((StringList*)(arg0->pStringList_4_))->GetString(var3)));
}
