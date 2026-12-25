#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Resource/Script.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif


struct FlagManager_0205faf4_3;
struct Struct_0205faf4_4;
struct FlagManager_0205faf4_13;
extern "C" int GetQuestState_0206e120(FlagManager_0205faf4_3* flagManager, int questId);
extern "C" int IsQuestMarkedCancelled_0206e260(Struct_0205faf4_4* flagManager, int questId);
extern "C" int IsQuestUnlocked_0206e2dc(FlagManager_0205faf4_13* flagManager, int questId);

extern "C" void* func_0202ae18(void);
extern "C" int IsLocalWirelessGuest_0202c540(void* wireless);
extern "C" void* func_0205ec34(void);
extern "C" int SetTalkTextIfKeyMatches_ov017_021b9bcc(int lineKey, const char* text);

static inline int inline_ov017_021ba524(FlagManager_0205faf4_3* arg0, int arg1, int arg2) {
    return GetQuestState_0206e120(arg0, arg1) == arg2;
}

struct Struct_ov017_021ba524 {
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

// USA: func_ov017_021ba524
extern "C" ARM int func_ov017_021ba524(Script::Parameter* arg0, int arg1) {
    if (gTalkScriptState_ov017_021d8438.unknown_10_ != 0) return 1;

    GameState* var0 = GameState::GetInstance();
    if (IsLocalWirelessGuest_0202c540(func_0202ae18()) != 0) return 1;

    GameObject* var1 = var0->GetGameObjectByIndex(0);
    struct Struct_ov017_021ba524* var2 = *(struct Struct_ov017_021ba524**)((char*)var1 + 0x130);
    int var3 = var2->unknown_4_;
    if (var3 > 0) return 1;

    FlagManager_0205faf4_3* var4 = (FlagManager_0205faf4_3*)func_0205ec34();
    int var5 = arg0[0].ToInt();
    int var6 = gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_0_;
    if (var6 != var5 && var6 > -1) {
        if (inline_ov017_021ba524(var4, var5, 1) || inline_ov017_021ba524(var4, var5, 2) ||
            (inline_ov017_021ba524(var4, gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_0_, 3) && inline_ov017_021ba524(var4, var5, 3) &&
             gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_0_ <= var5)) {
        } else {
            return 1;
        }
    }

    Script::Parameter* var7 = &arg0[1];
    arg0 = &arg0[2];
    switch (var7->ToInt()) {
    case -1:
        if (!inline_ov017_021ba524(var4, var5, 0)) return 1;
        break;
    case 0:
        if (!inline_ov017_021ba524(var4, var5, 2)) return 1;
        break;
    case 1:
        if (!IsQuestMarkedCancelled_0206e260((Struct_0205faf4_4*)var4, var5)) return 1;
        break;
    case 2:
        if (!inline_ov017_021ba524(var4, var5, 3)) return 1;
        break;
    case 3:
        if (!inline_ov017_021ba524(var4, var5, 1)) return 1;
        break;
    case 4:
        if (IsQuestUnlocked_0206e2dc((FlagManager_0205faf4_13*)var4, var5) && inline_ov017_021ba524(var4, var5, 0)) {
        } else {
            return 1;
        }
        break;
    }

    if (arg1 >= 5) {
        int var8 = arg0->ToInt();
        arg0++;
        if (var8 != 0) {
            if (GameState::GetInstance()->IsMorningDayOrEvening()) return 1;
            gTalkScriptState_ov017_021d8438.unknown_2_ = 1;
        }
    } else {
        if (gTalkScriptState_ov017_021d8438.unknown_2_ != 0) return 0;
    }

    int var9 = arg0[0].ToInt();
    const char* var10 = arg0[1].ToString();
    if (var10 == 0) return 0;
    if (SetTalkTextIfKeyMatches_ov017_021b9bcc(var9, var10) != 0) gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_0_ = var5;
    return 1;
}
