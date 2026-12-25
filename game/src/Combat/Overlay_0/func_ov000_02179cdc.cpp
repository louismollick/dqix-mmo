#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/GameStrings.h"

struct MessageWindow_020465c0 {
#if defined(jpn)
    char unknown_0_[0x28];
#else
    char unknown1_0_[0x5c];
#endif
    char* pTextBuffer_5c_;
};

struct Struct_ov000_02179cdc {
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

struct Struct_ov000_02176e3c {
    char unknown_0_[0x188];
    Struct_ov000_02179cdc unknown_188_;
};

struct Struct_ov000_02179cdc_2 {
    char unknown_0_[0xe];
    short unknown_e_;
    char unknown_10_[0x44 - 0x10];
    int unknown_44_;
    int unknown_48_;
    int unknown_4c_;
};

struct Struct_0209a678 {
    char unknown_0_[4];
    unsigned int unknown_4_0_ : 12;
    unsigned int unknown_5_4_ : 20;
    unsigned int unknown_8_0_ : 8;
};

struct Struct_ov000_02179cdc_3 {
#if defined(jpn)
    char unknown_0_[0x8b8];
#else
    char unknown1_0_[0x950];
#endif
    int unknown_950_;
};

struct Struct_ov000_02179cdc_4 {
#if defined(jpn)
    char unknown_0_[0x144];
#else
    char unknown1_0_[0x150];
#endif
    Struct_ov000_02179cdc_3* unknown_150_;
};

#if defined(jpn)
#define data_ov000_02183510 data_ov000_02184590
#endif
extern unsigned short data_ov000_02183510[];

extern "C" MessageWindow_020465c0* GetMessageWindow_020421a0(void);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" Struct_0209a678* FindPanelActionData_ov000_02170cf8(Struct_ov000_02179cdc_2* panel, int actionId);
extern "C" GameObject* GetPartyMemberBaseByIndex_0200ff1c(GameState* gameState, int index);
extern "C" void GetActionDescription_020dd040(int actionId, char* buffer);
extern "C" void func_02046608(MessageWindow_020465c0* arg0, int arg1, char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" void ClearMessageParams_02046380(MessageWindow_020465c0* window);
extern "C" int HasZeroMPCost_ov000_02153a8c(GameObject* combatant);
extern "C" int GetSkillAdjustedMPCost_020dd290(void*, unsigned int);
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0* window, int index, int number);
extern "C" void AppendText_02042058(char* buffer, const char* text);
struct TextWindowManager_0205d81c;
extern "C" void* FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
#if defined(jpn)
extern "C" void OpenTextWindow_0205d304(Struct_ov000_02179cdc* windowManager, char* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
extern char data_ov000_02185169[];
#else
extern "C" void OpenTextWindow_0205d304(Struct_ov000_02179cdc* windowManager, char* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);
#endif

// USA: func_ov000_02179cdc
extern "C" ARM void func_ov000_02179cdc(Struct_ov000_02176e3c* arg0, Struct_ov000_02179cdc_2* arg1) {
    char* var0;
    MessageWindow_020465c0* var1;
    if (arg1 == 0) {
        return;
    }
    char* var2 = GetMessageWindow_020421a0()->pTextBuffer_5c_;
#if defined(jpn)
    memset(var2, 0, 0x800);
#else
    memset(var2, 0, 0x960);
#endif
    GameState* var3 = GameState::GetInstance();
    GameObject* var4 = var3->GetCombatantByIndex(arg1->unknown_4c_);
    if (var4 == 0) {
        return;
    }
    Struct_ov000_02179cdc_4* var5 = (Struct_ov000_02179cdc_4*)var3->GetPartyMemberByIndex(arg1->unknown_4c_);
    if (var5 == 0) {
        return;
    }
    Struct_0209a678* var6 = FindPanelActionData_ov000_02170cf8(arg1, data_ov000_02183510[var5->unknown_150_->unknown_950_]);
    GameObject* var7 = GetPartyMemberBaseByIndex_0200ff1c(var3, arg1->unknown_4c_);
    if (var7 == 0) {
        return;
    }
    GetActionDescription_020dd040(var6->unknown_4_0_, var2);
#if !defined(jpn)
    char var8[0x800];
#endif
#if defined(jpn)
    var0 = var2;
#else
    func_02046608(GetMessageWindow_020421a0(), 10, var2, var8, 0x72, 0, 0);
    var0 = var8;
#endif
    var1 = GetMessageWindow_020421a0();
    ClearMessageParams_02046380(var1);
    int var9;
    if (HasZeroMPCost_ov000_02153a8c(var4) != 0) {
        var9 = 0;
    } else if (var6->unknown_8_0_ >= 0xff) {
        var9 = arg1->unknown_e_;
    } else {
        var9 = GetSkillAdjustedMPCost_020dd290(var7, var6->unknown_8_0_);
    }
    SetMessageNumber_020465c0(var1, 0, var9);
    SetMessageNumber_020465c0(var1, 1, arg1->unknown_e_);
#if defined(jpn)
    SetMessageNumberWidth_020465f0((unsigned char*)var1, 0, 3);
    SetMessageNumberWidth_020465f0((unsigned char*)var1, 1, 3);
    SetMessageNumberAlignment_020465d8((unsigned char*)var1, 0, 1);
    SetMessageNumberAlignment_020465d8((unsigned char*)var1, 1, 1);
    AppendText_02042058(var0, data_ov000_02185169);
#else
    AppendText_02042058(var0, GetGameString((eGameString)(0x3ec)));
#endif
    Struct_ov000_02179cdc* var10 = &arg0->unknown_188_;
    if (FindTextWindow_0205d81c((TextWindowManager_0205d81c*)var10, 0x16) != 0) {
#if defined(jpn)
        SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)var10, 0x16, (int)var0, 1);
#else
        SetTextWindowText_0205d5d0((TextWindowManager_0205d5d0*)var10, 0x16, (int)var0, 1, 0);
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
    var10->nextHeight_a2_ = 0xa;
#endif
#if defined(jpn)
    var10->nextX_a4_ = (var11 >> 3) + 0x16;
#else
    var10->nextX_a4_ = (var11 >> 3) + 0x10;
#endif
#if defined(jpn)
    var10->nextY_a6_ = var12 >> 3;
#else
    var10->nextY_a6_ = (short)(var12 >> 3) + 3;
#endif
    var10->nextTextX_a8_ = 7;
#if defined(jpn)
    var10->nextTextY_aa_ = 8;
#else
    var10->nextTextY_aa_ = 6;
#endif
    var10->nextCharacterAdvance_ac_ = 0xa;
    var10->nextLineHeight_ae_ = 0xe;
    var10->nextWindowId_b1_ = 0x16;
#if defined(jpn)
    OpenTextWindow_0205d304(var10, var0, 1, 0, 0, 1, 0);
#else
    OpenTextWindow_0205d304(var10, var0, 1, 0, 0, 1, 0, 0);
#endif
}
