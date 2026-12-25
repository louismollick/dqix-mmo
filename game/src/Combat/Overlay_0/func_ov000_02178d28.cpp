#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameStrings.h"

struct Struct_ov000_0215767c {
    char unknown_0_[4];
    unsigned int unknown_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    unsigned int unknown_8_0_ : 8;
};

struct Struct_ov000_02178d28 {
    char unknown_0_[0xe];
    short unknown_e_;
    char unknown_10_[0x20 - 0x10];
    signed char unknown_20_;
    char unknown_21_[0x44 - 0x21];
    int unknown_44_;
    int unknown_48_;
    int unknown_4c_;
};

struct Struct_ov000_0217636c {
    char unknown_0_[0xa0];
    short nextWidth_a0_;
    short nextHeight_a2_;
    short nextX_a4_;
    short nextY_a6_;
    short nextTextX_a8_;
    short nextTextY_aa_;
    short nextCharacterAdvance_ac_;
    short nextLineHeight_ae_;
    char unknown_b0_;
    unsigned char nextWindowId_b1_;
};

struct Struct_ov000_02178d28_2 {
    char unknown_0_[0x188];
    Struct_ov000_0217636c unknown_188_;
};

struct Struct_ov000_02184294 {
#if defined(jpn)
    char unknown_0_[0x28];
#else
    char unknown1_0_[0x5c];
#endif
    char* pTextBuffer_5c_;
};

struct MessageWindow_020465c0;

extern "C" Struct_ov000_02184294* GetMessageWindow_020421a0(void);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" Struct_ov000_0215767c* GetPanelSpell_ov000_02171674(void*, int);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void GetActionDescription_020dd040(int actionId, char* buffer);
extern "C" void func_02046608(Struct_ov000_02184294* arg0, int arg1, const char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void ClearMessageParams_02046380(Struct_ov000_02184294* window);
extern "C" int HasZeroMPCost_ov000_02153a8c(GameObject* combatant);
extern "C" int GetSkillAdjustedMPCost_020dd290(void*, unsigned int);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" int AppendText_02042058(char* buffer, const char* text);
struct TextWindowManager_0205d81c;
extern "C" void* FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(Struct_ov000_0217636c* windowManager, char* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
extern char data_ov000_02185169[];
#else
extern "C" void OpenTextWindow_0205d304(Struct_ov000_0217636c* windowManager, char* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: func_ov000_02178d28
extern "C" ARM void func_ov000_02178d28(Struct_ov000_02178d28_2* arg0, Struct_ov000_02178d28* arg1) {
    char* var0;
    GameObject* var1;
    Struct_ov000_0215767c* var2;
    GameObject* var3;
    Struct_ov000_02184294* var4;
    if (arg1 == NULL) {
        return;
    }
    int var5 = arg1->unknown_20_;
    char* var6 = GetMessageWindow_020421a0()->pTextBuffer_5c_;
#if defined(jpn)
    memset(var6, 0, 0x800);
#else
    memset(var6, 0, 0x960);
#endif
    GameState* var7 = GameState::GetInstance();
    var2 = GetPanelSpell_ov000_02171674(arg1, var5);
    if (var2 == NULL) {
        return;
    }
    var1 = var7->GetCombatantByIndex(arg1->unknown_4c_);
    if (var1 == NULL) {
        return;
    }
    var3 = GetPartyMemberBaseByIndex_0200ff1c(var7, arg1->unknown_4c_);
    if (var3 == NULL) {
        return;
    }
#if !defined(jpn)
    char var8[0x800];
#endif
    GetActionDescription_020dd040(var2->unknown_4_0_, var6);
#if defined(jpn)
    var0 = var6;
#else
    func_02046608(GetMessageWindow_020421a0(), 10, var6, var8, 0x72, 0, 0);
    var0 = var8;
#endif
    var4 = GetMessageWindow_020421a0();
    ClearMessageParams_02046380(var4);
    int var9;
    if (HasZeroMPCost_ov000_02153a8c(var1)) {
        var9 = 0;
    } else if (var2->unknown_4_0_ == 0x28 && arg1->unknown_e_ < 0x14) {
        var9 = 0x14;
    } else if (var2->unknown_8_0_ >= 0xff) {
        var9 = arg1->unknown_e_;
    } else {
        var9 = GetSkillAdjustedMPCost_020dd290(var3, var2->unknown_8_0_);
    }
    SetMessageNumber_020465c0((MessageWindow_020465c0*)var4, 0, var9);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)var4, 1, arg1->unknown_e_);
#if defined(jpn)
    SetMessageNumberWidth_020465f0((unsigned char*)var4, 0, 3);
    SetMessageNumberWidth_020465f0((unsigned char*)var4, 1, 3);
    SetMessageNumberAlignment_020465d8((unsigned char*)var4, 0, 1);
    SetMessageNumberAlignment_020465d8((unsigned char*)var4, 1, 1);
    AppendText_02042058(var0, data_ov000_02185169);
#else
    AppendText_02042058(var0, GetGameString((eGameString)(0x3ec)));
#endif
    Struct_ov000_0217636c* var10 = &arg0->unknown_188_;
    if (FindTextWindow_0205d81c((TextWindowManager_0205d81c*)var10, 0x22) != NULL) {
#if defined(jpn)
        SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)var10, 0x22, (int)var0, 1);
#else
        SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)var10, 0x22, (int)var0, 1, 0);
#endif
        return;
    }
    int var11 = arg1->unknown_44_;
    int var12 = arg1->unknown_48_;
#if defined(jpn)
    var10->nextWidth_a0_ = 0xc;
#else
    var10->nextWidth_a0_ = 0x10;
#endif
#if defined(jpn)
    var10->nextHeight_a2_ = 6;
#else
    var10->nextHeight_a2_ = 10;
#endif
#if defined(jpn)
    var10->nextX_a4_ = (var11 >> 3) + 0x16;
#else
    var10->nextX_a4_ = (var11 >> 3) + 0x10;
#endif
    var10->nextY_a6_ = var12 >> 3;
    var10->nextTextX_a8_ = 7;
#if defined(jpn)
    var10->nextTextY_aa_ = 8;
#else
    var10->nextTextY_aa_ = 6;
#endif
    var10->nextCharacterAdvance_ac_ = 10;
    var10->nextLineHeight_ae_ = 0xe;
    var10->nextWindowId_b1_ = 0x22;
#if defined(jpn)
    OpenTextWindow_0205d304(var10, var0, 0, 0, 0, 1, 0);
#else
    OpenTextWindow_0205d304(var10, var0, 0, 0, 0, 1, 0, 0);
#endif
}
