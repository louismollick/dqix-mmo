#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_ov017_021d8438 {
    unsigned char unknown_0_;
    unsigned char unknown_1_;
    unsigned char unknown_2_;
    unsigned char unknown_3_;
    int unknown_4_[];
};
extern struct Struct_ov017_021d8438 gTalkScriptState_ov017_021d8438;

struct Struct_ov017_021d7c54_5 {
    signed char unknown_0_;
    signed char unknown_1_;
};
extern struct Struct_ov017_021d7c54_5 gTalkScriptMatchedQuestIds_ov017_021d7c54;

extern "C" Script::OpcodeLookupEntry data_ov017_021d7c58[];

// USA: func_ov017_021ba810
extern "C" ARM int func_ov017_021ba810(const void* arg0, unsigned int arg1, int arg2, int arg3, int arg4, int arg5, int arg6) {
    Script var3;
    if (arg2 < 0 || arg2 > 999) {
        return 0;
    }
    gTalkScriptState_ov017_021d8438.unknown_4_[0] = arg3;
    gTalkScriptState_ov017_021d8438.unknown_4_[6] = arg2;
    gTalkScriptState_ov017_021d8438.unknown_4_[1] = arg4;
    gTalkScriptState_ov017_021d8438.unknown_4_[3] = 0;
    gTalkScriptState_ov017_021d8438.unknown_4_[4] = 0;
    gTalkScriptState_ov017_021d8438.unknown_4_[5] = arg5;
    gTalkScriptState_ov017_021d8438.unknown_4_[7] = arg6;
    gTalkScriptState_ov017_021d8438.unknown_2_ = 0;
    gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_0_ = -1;
    gTalkScriptState_ov017_021d8438.unknown_0_ = 0;
    gTalkScriptState_ov017_021d8438.unknown_1_ = 0;
    gTalkScriptState_ov017_021d8438.unknown_4_[2] = 0;
    gTalkScriptMatchedQuestIds_ov017_021d7c54.unknown_1_ = -1;
    var3.Initialize();
    var3.SetOpcodeLookup(data_ov017_021d7c58);
    var3.Load(arg0, arg1);
    var3.Execute();
    if (gTalkScriptState_ov017_021d8438.unknown_4_[3] != 0) {
        return gTalkScriptState_ov017_021d8438.unknown_4_[3];
    }
    return gTalkScriptState_ov017_021d8438.unknown_4_[4];
}
