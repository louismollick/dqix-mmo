#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Script.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct LocalWireless_0202c1a4;
extern "C" LocalWireless_0202c1a4* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(LocalWireless_0202c1a4* wireless);

extern "C" int SetTalkTextIfKeyMatches_ov017_021b9bcc(int lineKey, const char* text);

struct Struct_ov017_021d8438_5 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    int storyStep_4_;
    unsigned char unknown_8_[8];
    int pOverrideText_10_;
};
extern Struct_ov017_021d8438_5 gTalkScriptState_ov017_021d8438;

struct Struct_ov017_021d7c54_4 {
    signed char unknown_0_;
    signed char unknown_1_;
};
extern Struct_ov017_021d7c54_4 gTalkScriptMatchedQuestIds_ov017_021d7c54;

// USA: func_ov017_021ba280
extern "C" ARM int func_ov017_021ba280(Script::Parameter* arg0, int arg1) {
    if (gTalkScriptState_ov017_021d8438.pOverrideText_10_ != 0) return 1;
    if (gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_0_ > -1) return 1;
    if (gTalkScriptState_ov017_021d8438.unknown_1_ != 0) return 1;
    if (gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_1_ > -1) return 1;

    GameState::GetInstance();
    LocalWireless_0202c1a4* var0 = func_0202ae18();
    if (!IsLocalWirelessOn_0202b7d8((int*)var0)) return 1;
    if (GetOwnProtagonistObjectIndex_0202c1a4(var0) == 0) return 1;

    int var1 = arg0[0].ToInt();
    Script::Parameter* var2 = &arg0[1];
    arg0 += 2;
    int var3 = var2->ToInt();
    if (var1 >= 0 && (gTalkScriptState_ov017_021d8438.storyStep_4_ < var1 || var3 < gTalkScriptState_ov017_021d8438.storyStep_4_)) return 1;

    if (arg1 >= 5) {
        int var4 = arg0->ToInt();
        arg0++;
        if (var4 != 0) {
            if (GameState::GetInstance()->IsMorningDayOrEvening()) return 1;
            gTalkScriptState_ov017_021d8438.unknown_2_ = 1;
        }
    } else {
        if (gTalkScriptState_ov017_021d8438.unknown_2_ != 0) return 1;
    }

    int var5 = arg0[0].ToInt();
    const char* var6 = arg0[1].ToString();
    if (var6 == NULL) return 0;
    if (SetTalkTextIfKeyMatches_ov017_021b9bcc(var5, var6) != 0) gTalkScriptState_ov017_021d8438.unknown_0_ = 1;
    return 1;
}
