#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Script.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" int SetTalkTextIfKeyMatches_ov017_021b9bcc(int lineKey, const char* text);

struct Struct_ov017_021ba3dc {
    char unknown_0_[4];
    unsigned short unknown_4_;
};

struct Struct_ov017_021d8438 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    int unknown_4_;
    unsigned char unknown_8_[8];
    int unknown_10_;
};
extern struct Struct_ov017_021d8438 gTalkScriptState_ov017_021d8438;

struct Struct_ov017_021d7c54_5 {
    signed char unknown_0_;
    signed char unknown_1_;
};
extern struct Struct_ov017_021d7c54_5 gTalkScriptMatchedQuestIds_ov017_021d7c54;

// USA: func_ov017_021ba3dc
extern "C" ARM int func_ov017_021ba3dc(Script::Parameter* arg0, int arg1) {
    if (gTalkScriptState_ov017_021d8438.unknown_10_ != 0) return 1;
    if (gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_1_ > -1) return 1;

    GameState* var0 = GameState::GetInstance();
    if (IsLocalWirelessGuest_0202c540(func_0202ae18()) != 0) return 1;

    GameObject* var1 = var0->GetGameObjectByIndex(0);
    struct Struct_ov017_021ba3dc* var2 = *(struct Struct_ov017_021ba3dc**)((char*)var1 + 0x130);
    int var3 = var2->unknown_4_;
    if (var3 > 0) return 1;

    int var4 = arg0[0].ToInt();
    Script::Parameter* var5 = &arg0[1];
    arg0 = &arg0[2];
    int var6 = var5->ToInt();
    if (var4 >= 0 && (gTalkScriptState_ov017_021d8438.unknown_4_ < var4 || var6 < gTalkScriptState_ov017_021d8438.unknown_4_)) return 1;

    if (arg1 >= 5) {
        int var7 = arg0->ToInt();
        arg0++;
        if (var7 != 0) {
            if (GameState::GetInstance()->IsMorningDayOrEvening()) return 1;
            gTalkScriptState_ov017_021d8438.unknown_2_ = 1;
        }
    } else {
        if (gTalkScriptState_ov017_021d8438.unknown_2_ != 0) return 1;
    }

    int var8 = arg0[0].ToInt();
    const char* var9 = arg0[1].ToString();
    if (var9 == 0) return 0;
    if (SetTalkTextIfKeyMatches_ov017_021b9bcc(var8, var9) != 0) gTalkScriptState_ov017_021d8438.unknown_1_ = 1;
    return 1;
}
