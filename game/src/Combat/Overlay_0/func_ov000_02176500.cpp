#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Combat/Main/BattleList.h"
#include "Resource/StringList.h"

struct Struct_0201099c_3;

extern "C" int AppendFrameTag_02041c08(char* buffer, int entryIndex, int leftMargin, int topMargin, int rightMargin, int bottomMargin);
extern "C" int AppendCursorTag_02041ea4(char* buffer, int entryIndex);
extern "C" int AppendMenuEntry_02041b70(char* buffer, int entryIndex, const char* text);
extern "C" int AppendTextColorTag_02041e70(char* buffer, int colorIndex);
extern "C" int AppendXPositionTag_02041a28(char* buffer, int x);
extern "C" int AppendText_02042058(char* buffer, const char* text);

struct Struct_ov000_02176500 {
    char unknown_0_[0x3b];
    unsigned char unknown_3b_0_ : 1;
    unsigned char unknown_3b_1_ : 1;
    unsigned char unknown_3b_2_ : 1;
    unsigned char unknown_3b_3_ : 1;
};

struct Struct_ov000_02176500_2 {
    char unknown_0_[0x138];
    struct Struct_ov000_02176500* unknown_138_;
};

struct Struct_ov000_02176500_3 {
    char unknown_0_[4];
    struct Struct_0201099c_3* unknown_4_;
    char unknown_8_[0x1c - 0x8];
    signed char commandType_1c_;
    char unknown_1d_[0x4c - 0x1d];
    int memberIndex_4c_;
};

extern int gMemberCommandMenuOrder_ov000_021834f8[6];

// USA: func_ov000_02176500
extern "C" ARM void func_ov000_02176500(struct Struct_ov000_02176500_3* arg0, char* arg1, int arg2) {
    if (arg1 == NULL || arg0->unknown_4_ == NULL) {
        return;
    }
    GameObject* var0 = GetPartyMemberBaseByIndex_0200ff1c(GameState::GetInstance(), arg0->memberIndex_4c_);
    if (var0 == NULL) {
        return;
    }
    int var1 = 0;
    if (((struct Struct_ov000_02176500_2*)var0)->unknown_138_->unknown_3b_3_) {
        var1 = 1;
    }
    int var2 = arg0->commandType_1c_;
    if (arg2) {
        AppendFrameTag_02041c08(arg1, var2, 8, 5, 5, 5);
    }
    AppendCursorTag_02041ea4(arg1, var2);
    for (int var3 = 0; var3 < 6; var3++) {
        int var4 = gMemberCommandMenuOrder_ov000_021834f8[var3];
        if (var1 == 0 && var4 == 5) {
            AppendTextColorTag_02041e70(arg1, 3);
        }
        AppendMenuEntry_02041b70(arg1, var4, (const char*)((int)((StringList*)(arg0->unknown_4_))->GetString((short)(var4 + 0x7534))));
        if (var3 == 5) {
            return;
        }
        if (var3 & 1) {
            AppendText_02042058(arg1, (const char*)((int)((StringList*)(arg0->unknown_4_))->GetString(0)));
        } else {
            AppendXPositionTag_02041a28(arg1, 0x45);
        }
        AppendTextColorTag_02041e70(arg1, 0xf);
    }
}
