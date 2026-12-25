#include <globaldefs.h>
#include "GameState/GameState.h"


struct Struct_ov008_0218aa24_6 {
    char unknown_0_[0xc];
    unsigned int unknown_c_0_ : 4;
    unsigned int unknown_c_4_ : 4;
    unsigned int unknown_d_0_ : 7;
    unsigned int unknown_d_7_ : 17;
    char unknown_10_[0x2e - 0x10];
    unsigned char unknown_2e_0_ : 1;
    unsigned char unknown_2e_1_ : 7;
    char unknown_2f_[0x4e - 0x2f];
    unsigned char unknown_4e_0_ : 1;
    unsigned char unknown_4e_1_ : 4;
    unsigned char unknown_4e_5_ : 3;
    unsigned char unknown_4f_;
};

struct Struct_ov008_0218aa24_4 {
    unsigned char unknown_0_0_ : 8;
};

struct Struct_ov008_0218aa24_5 {
    char unknown_0_[0x16c];
    unsigned short unknown_16c_[(0x186 - 0x16c) / 2];
    Struct_ov008_0218aa24_4 unknown_186_[0x49c - 0x186];
    unsigned char unknown_49c_0_ : 1;
    unsigned char unknown_49c_1_ : 7;
    char unknown1_49d_[0x950 - 0x49d];
    int unknown_950_;
};

struct Struct_ov008_0218aa24_7 {
    char unknown1_0_[0x150];
    Struct_ov008_0218aa24_5* unknown_150_;
};

struct Struct_ov008_0218aa24 {
    char unknown_0_[0x56a];
    unsigned char unknown_56a_;
};

struct Struct_ov008_0218aa24_2 {
    char unknown_0_[0x115];
    signed char unknown_115_;
    char unknown_116_[0x13d - 0x116];
    signed char unknown_13d_;
};

struct Struct_ov008_0218aa24_3 {
    char unknown_0_[0x18];
    char unknown_18_[0xb8 - 0x18];
    short unknown_b8_;
    short unknown_ba_;
    short unknown_bc_;
    short unknown_be_;
    short unknown_c0_;
    short unknown_c2_;
    short unknown_c4_;
    short unknown_c6_;
    char unknown_c8_;
    unsigned char unknown_c9_;
    char unknown_ca_[0xcd - 0xca];
    unsigned char unknown_cd_;
    char unknown_ce_[0x1f8 - 0xce];
    Struct_ov008_0218aa24_2* unknown_1f8_;
    char unknown_1fc_[0x278 - 0x1fc];
    char unknown_278_[0x2a0 - 0x278];
    char* unknown_2a0_;
    char unknown1_2a4_[0xdf6 - 0x2a4];
    char unknown_df6_[0xe1c - 0xdf6];
    unsigned int unknown_e1c_0_ : 12;
    unsigned int unknown_e1d_4_ : 4;
    unsigned int unknown_e1e_0_ : 5;
    unsigned int unknown_e1e_5_ : 11;
    char unknown_e20_[0xeb9 - 0xe20];
    signed char protagonistObjectIndex_eb9_;
    char unknown_eba_[0xebc - 0xeba];
    Struct_ov008_0218aa24_6* pGuest_ebc_;
};

struct StringList_02072a68_2;
struct TextWindowManager_0205de24_2;
struct TextWindowManager_0205d81c;

extern char data_ov008_0218b590[];

extern "C" void* GetMessageWindow_020421a0();
extern "C" void __clear(void* arg0, unsigned int arg1);
extern "C" void ClearMessageParams_02046380(void* window);
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(Struct_02046574_2*, int, char*);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(MessageWindow_020465c0*, int, int);
extern "C" char* FindStringInList_02072a68(StringList_02072a68_2*, int);
extern "C" void func_02046608(void* arg0, int arg1, char* arg2, char* arg3, int arg4, int arg5, unsigned char arg6);
extern "C" int func_020420e8(const char* arg0, int arg1);
extern "C" void SetNextTextWindowBGLayer_0205de24(TextWindowManager_0205de24_2*, unsigned char, unsigned char);
extern "C" void* memset(void* arg0, int arg1, unsigned int arg2);
extern "C" Struct_ov008_0218aa24* func_02053c6c(unsigned char*);
extern "C" void ForceCloseBattleRecordsDialog_ov008_0218b240(Struct_ov008_0218aa24_3* battleRecordsDialog);
extern "C" void func_02042764(const void* arg0, char* arg1, int arg2);
extern "C" void* FindTextWindow_0205d81c(TextWindowManager_0205d81c*, int);
extern "C" int AppendPositionTag_02041a90(char* buffer, int x, int y);
extern "C" void AppendText_02042058(char* buffer, const char* text);
extern "C" void AppendHorizontalLineSegmentTag_02041cf4(char* buffer, int colorIndex, int left, int right, int y);
extern "C" int AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" void SetMessageNumberAlignment_020465d8(unsigned char*, int, unsigned char);
extern "C" void SetMessageNumberWidth_020465f0(unsigned char*, int, unsigned char);
extern "C" void OpenTextWindow_0205d304(void* windowManager, void* text, int arg2, int isVerticallyCentered, int hasPageArrows, int isSizedToText, int margins, int font);

// USA: func_ov008_0218aa24
extern "C" ARM void func_ov008_0218aa24(Struct_ov008_0218aa24_3* arg0) {
    char var16[0x80];
    char var17[0x40];
    char var18[0x30];

    void* var19 = GetMessageWindow_020421a0();
    GameState* var20 = GameState::GetInstance();
    __clear(var17, 0x40);
    ClearMessageParams_02046380(var19);
    SetMessageString_02046574((Struct_02046574_2*)var19, 0, data_ov008_0218b590);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)var19, 2, 0x21);
    func_02046608(var19, 10, FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_278_, 0x1f8), var17, 0x100, 0, 0);
    int var21 = (func_020420e8(var17, 0) + 0x17) & ~7;
    if (var21 < 0x58) var21 = 0x58;
    SetNextTextWindowBGLayer_0205de24((TextWindowManager_0205de24_2*)arg0->unknown_18_, 0, 2);
    arg0->unknown_c9_ = 0;
    arg0->unknown_bc_ = 0x20 - (var21 >> 3);
    arg0->unknown_be_ = 0;
    arg0->unknown_c0_ = 8;
    arg0->unknown_c2_ = 3;
    arg0->unknown_b8_ = var21 >> 3;
    arg0->unknown_ba_ = 7;
    arg0->unknown_c4_ = 10;
    arg0->unknown_c6_ = 12;
    arg0->unknown_cd_ = 1;
    memset(arg0->unknown_2a0_, 0, 0x960);
    __clear(var18, 0x30);

    int var22;
    unsigned char var23;
    int var24;
    unsigned char var25;
    int var26;
    const void* var27;
    if (arg0->pGuest_ebc_ == 0) {
        int var28 = 0;
        Struct_ov008_0218aa24_7* var29 = (Struct_ov008_0218aa24_7*)var20->GetPartyMemberByIndex(arg0->protagonistObjectIndex_eb9_);
        Struct_ov008_0218aa24* var30 = 0;
        if (var29 == 0) {
            var28 = 1;
        } else {
            var30 = func_02053c6c((unsigned char*)var29);
            if (var30 == 0) var28 = 1;
        }
        if (var28) {
            ForceCloseBattleRecordsDialog_ov008_0218b240(arg0);
            return;
        }
        Struct_ov008_0218aa24_5* var31 = var29->unknown_150_;
        var22 = var31->unknown_950_;
        var25 = var31->unknown_186_[var22].unknown_0_0_;
        var26 = var31->unknown_16c_[var22];
        var27 = arg0->unknown_df6_;
        var24 = var31->unknown_49c_0_;
        var23 = var30->unknown_56a_;
    } else {
        Struct_ov008_0218aa24_6* var32 = arg0->pGuest_ebc_;
        var22 = var32->unknown_c_0_;
        var26 = var32->unknown_d_0_;
        var24 = var32->unknown_2e_0_;
        var25 = var32->unknown_4e_1_;
        var23 = var32->unknown_4f_;
        var27 = var32;
    }
    func_02042764(var27, var18, 1);
    FindTextWindow_0205d81c((TextWindowManager_0205d81c*)arg0->unknown_18_, 0);
    AppendPositionTag_02041a90(arg0->unknown_2a0_, (var21 - func_020420e8(var18, 0)) / 2, 3);
    AppendText_02042058(arg0->unknown_2a0_, var18);
    AppendHorizontalLineSegmentTag_02041cf4(arg0->unknown_2a0_, 0x7fff, 2, var21 - 2, 0xf);

    char* var33;
    if (var24) {
        var33 = FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_278_, (short)(var22 + 0x46));
    } else {
        var33 = FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_278_, (short)var22);
    }
    int var34 = (var21 - func_020420e8(var33, 0)) / 2;
    if (var25 != 0) var34 -= 5;
    AppendPositionTag_02041a90(arg0->unknown_2a0_, var34, 0x12);
    AppendText_02042058(arg0->unknown_2a0_, var33);
    if (var25 != 0) {
        if (var25 >= 10) {
            var25 = 10;
            AppendTextColorTag_02041e70(arg0->unknown_2a0_, 0xd);
        } else {
            AppendTextColorTag_02041e70(arg0->unknown_2a0_, 5);
        }
        int var35 = var34 + func_020420e8(var33, 0);
        var33 = FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_278_, (short)(var25 + 0x12c));
        AppendPositionTag_02041a90(arg0->unknown_2a0_, var35 + 2, 0x12);
        AppendText_02042058(arg0->unknown_2a0_, var33);
        AppendTextColorTag_02041e70(arg0->unknown_2a0_, 0xf);
    }

    ClearMessageParams_02046380(var19);
    SetMessageNumber_020465c0((MessageWindow_020465c0*)var19, 0, var26);
    SetMessageNumberAlignment_020465d8((unsigned char*)var19, 0, 0);
    SetMessageNumberWidth_020465f0((unsigned char*)var19, 0, 3);
    func_02046608(var19, 10, FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_278_, 0x1f6), var16, 0x100, 0, 0);
    AppendPositionTag_02041a90(arg0->unknown_2a0_, (var21 >> 1) - 13, 0x1e);
    AppendText_02042058(arg0->unknown_2a0_, var16);
    AppendHorizontalLineSegmentTag_02041cf4(arg0->unknown_2a0_, 0x7fff, 2, var21 - 2, 0x28);
    memset(var16, 0, 0x80);
    SetMessageString_02046574((Struct_02046574_2*)var19, 0, FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_278_, (short)(arg0->unknown_e1d_4_ + 0x1f9)));
    SetMessageNumber_020465c0((MessageWindow_020465c0*)var19, 2, arg0->unknown_e1e_0_);
    func_02046608(var19, 10, FindStringInList_02072a68((StringList_02072a68_2*)arg0->unknown_278_, 0x1f8), var16, 0x100, 0, 0);
    AppendPositionTag_02041a90(arg0->unknown_2a0_, 12, 0x2a);
    AppendText_02042058(arg0->unknown_2a0_, var16);
    OpenTextWindow_0205d304(arg0->unknown_18_, arg0->unknown_2a0_, 0, 0, 0, 1, 0, 0);
    arg0->unknown_1f8_->unknown_115_ = (signed char)var23;
    arg0->unknown_1f8_->unknown_13d_ = (signed char)var23;
}
