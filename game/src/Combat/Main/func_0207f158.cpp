#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0207f158 {
    int value_0_;
    short textId_4_;
    short x_6_;
    short y_8_;
    short width_a_;
    short height_c_;
    short stringId_e_;
    short messageParamIndex_10_;
    unsigned char entryType_12_;
    unsigned char unknown_13_0_ : 4;
    unsigned char unknown_13_4_ : 4;
    unsigned char unknown_14_0_ : 2;
    unsigned char unknown_14_2_ : 6;
    unsigned char unknown_15_[3];
    short unknown_18_;
    short unknown_1a_;
    short unknown_1c_;
    short unknown_1e_;
    short unknown_20_;
    short unknown_22_;
    short unknown_24_;
    short unknown_26_;
    short offsetX_28_;
    unsigned char flags_2a_;
    unsigned char wrapWidth_2b_;
    unsigned char lineHeight_2c_;
    unsigned char unknown_2d_;
};
struct Struct_0207f158_2;
extern "C" void AppendMenuLayoutTextEntry_0207f5d0(Struct_0207f158_2*, Struct_0207f158*);
extern void* gMenuLayoutTextScriptContext_02108ee0[2];

// USA: RunAppendMenuLayoutTextEntryCommand_0207f158
extern "C" ARM int RunAppendMenuLayoutTextEntryCommand_0207f158(Script::Parameter* params) {
    Struct_0207f158 textEntry;
    textEntry.value_0_ = 0;
    textEntry.textId_4_ = -1;
    textEntry.y_8_ = 0;
    textEntry.x_6_ = 0;
    textEntry.height_c_ = 0;
    textEntry.width_a_ = 0;
    textEntry.stringId_e_ = -1;
    textEntry.messageParamIndex_10_ = -1;
    textEntry.entryType_12_ = 0;
    textEntry.unknown_13_0_ = 10;
    textEntry.unknown_13_4_ = 0;
    textEntry.unknown_14_0_ = 0;
    textEntry.unknown_14_2_ = 3;
    textEntry.unknown_18_ = -1;
    textEntry.unknown_1c_ = -1;
    textEntry.unknown_20_ = -1;
    textEntry.unknown_24_ = -1;
    textEntry.offsetX_28_ = 0;
    textEntry.flags_2a_ = 0;
#if !defined(jpn)
    textEntry.wrapWidth_2b_ = 0;
    textEntry.lineHeight_2c_ = 0;
#endif
    textEntry.textId_4_ = params[0].ToInt();
    textEntry.x_6_ = params[1].ToInt();
    textEntry.y_8_ = params[2].ToInt();
    textEntry.entryType_12_ = params[3].ToInt();
    switch (textEntry.entryType_12_) {
    case 0:
        textEntry.unknown_13_0_ = params[4].ToInt();
        textEntry.unknown_13_4_ = params[5].ToInt();
        textEntry.stringId_e_ = params[6].ToInt();
        break;
    case 1:
        textEntry.width_a_ = params[4].ToInt();
        textEntry.height_c_ = params[5].ToInt();
        textEntry.unknown_13_4_ = params[6].ToInt();
        break;
    case 2:
        textEntry.unknown_13_0_ = params[4].ToInt();
        textEntry.unknown_13_4_ = params[5].ToInt();
        textEntry.stringId_e_ = params[6].ToInt();
        textEntry.messageParamIndex_10_ = params[7].ToInt();
        break;
    case 3:
        textEntry.unknown_13_0_ = params[4].ToInt();
        textEntry.unknown_13_4_ = params[5].ToInt();
        textEntry.stringId_e_ = params[6].ToInt();
        textEntry.unknown_14_0_ = params[7].ToInt();
        textEntry.unknown_14_2_ = params[8].ToInt();
        textEntry.messageParamIndex_10_ = params[9].ToInt();
        break;
    case 4:
        textEntry.unknown_13_0_ = params[4].ToInt();
        textEntry.unknown_13_4_ = params[5].ToInt();
        break;
    case 5:
        textEntry.unknown_13_0_ = params[4].ToInt();
        textEntry.unknown_13_4_ = params[5].ToInt();
        textEntry.unknown_14_0_ = params[6].ToInt();
        textEntry.unknown_14_2_ = params[7].ToInt();
        textEntry.messageParamIndex_10_ = params[8].ToInt();
        break;
    }
    AppendMenuLayoutTextEntry_0207f5d0((Struct_0207f158_2*)gMenuLayoutTextScriptContext_02108ee0[1], &textEntry);
    return 1;
}
