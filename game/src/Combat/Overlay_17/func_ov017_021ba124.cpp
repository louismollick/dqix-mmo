#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Script.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

struct Struct_0201c1c8 { int unknown_0_; union { int unknown_0_; float unknown1_0_; } unknown_4_; };

struct Struct_01ff91ac_24;

struct LocalWireless_0202c1a4 { char unknown_0_[0x1038]; signed char protagonistObjectIndexByConsole_1038_[16]; };
extern "C" int* func_0202ae18(void);
extern "C" int IsLocalWirelessOn_0202b7d8(int* wireless);
extern "C" signed char GetOwnProtagonistObjectIndex_0202c1a4(struct LocalWireless_0202c1a4* wireless);

struct Struct_0205faf4;

struct Struct_0201c3a4 { int unknown_0_; void* unknown_4_; };

extern "C" int SetTalkTextIfKeyMatches_ov017_021b9bcc(int lineKey, void* text);

struct Struct_ov017_021d8438_4 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    int storyStep_4_;
    unsigned char unknown_8_[8];
    int pOverrideText_10_;
};
extern struct Struct_ov017_021d8438_4 gTalkScriptState_ov017_021d8438;

struct Struct_ov017_021d7c54_3 { signed char unknown_0_; signed char unknown_1_; };
extern struct Struct_ov017_021d7c54_3 gTalkScriptMatchedQuestIds_ov017_021d7c54;

// USA: func_ov017_021ba124
extern "C" ARM int func_ov017_021ba124(struct Struct_0201c1c8* arg0, int arg1) {
    if (gTalkScriptState_ov017_021d8438.pOverrideText_10_ != 0) return 1;
    if (gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_0_ > -1) return 1;
    if (gTalkScriptState_ov017_021d8438.unknown_1_ != 0) return 1;
    if (gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_1_ > -1) return 1;

    GameState::GetInstance();
    struct LocalWireless_0202c1a4* var0 = (struct LocalWireless_0202c1a4*)func_0202ae18();
    if (!IsLocalWirelessOn_0202b7d8((int*)var0)) return 1;
    if (GetOwnProtagonistObjectIndex_0202c1a4(var0) != 0) return 1;

    int var1 = ((Script::Parameter*)arg0)->ToInt();
    struct Struct_0201c1c8* var2 = (struct Struct_0201c1c8*)((char*)arg0 + 8);
    arg0 = (struct Struct_0201c1c8*)((char*)arg0 + 16);
    int var3 = ((Script::Parameter*)var2)->ToInt();
    if (var1 >= 0 && (gTalkScriptState_ov017_021d8438.storyStep_4_ < var1 || var3 < gTalkScriptState_ov017_021d8438.storyStep_4_)) return 1;

    if (arg1 >= 5) {
        int var4 = ((Script::Parameter*)arg0)->ToInt();
        arg0 = (struct Struct_0201c1c8*)((char*)arg0 + 8);
        if (var4 != 0) {
            if (((GameState*)((struct Struct_0205faf4*)GameState::GetInstance()))->IsMorningDayOrEvening()) return 1;
            gTalkScriptState_ov017_021d8438.unknown_2_ = 1;
        }
    } else {
        if (gTalkScriptState_ov017_021d8438.unknown_2_ != 0) return 1;
    }

    int var5 = ((Script::Parameter*)arg0)->ToInt();
    void* var6 = (void*)((Script::Parameter*)((struct Struct_0201c3a4*)((char*)arg0 + 8)))->ToString();
    if (var6 == 0) return 0;
    if (SetTalkTextIfKeyMatches_ov017_021b9bcc(var5, var6) != 0) gTalkScriptState_ov017_021d8438.unknown_0_ = 1;
    return 1;
}
