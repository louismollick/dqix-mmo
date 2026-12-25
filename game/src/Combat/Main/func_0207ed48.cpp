#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "Resource/Script.h"
struct Struct_0207ed48 {
    void* unknown_0_;
    void* unknown_4_;
    short unknown_8_;
    short unknown_a_;
    short unknown_c_;
    short unknown_e_;
    short unknown_10_;
    unsigned char unknown_12_0_:4;
    unsigned char unknown_12_4_:4;
    unsigned char unknown_13_, unknown_14_, unknown_15_;
};
struct Struct_0207f018;
struct Struct_02108ed8 { SafeAllocator* unknown_0_; Struct_0207f018* unknown_4_; };
extern Struct_02108ed8 gMenuLayoutWindowScriptContext_02108ed8;
extern "C" void AppendMenuLayoutWindowEntry_0207f018(Struct_0207f018*, Struct_0207ed48*);
// USA: RunAppendMenuLayoutWindowEntryCommand_0207ed48
extern "C" ARM int RunAppendMenuLayoutWindowEntryCommand_0207ed48(Script::Parameter* params) {
    Struct_0207ed48 windowEntry;
    windowEntry.unknown_0_ = 0;
    windowEntry.unknown_4_ = 0;
    windowEntry.unknown_8_ = -1;
    windowEntry.unknown_c_ = 0;
    windowEntry.unknown_a_ = 0;
    windowEntry.unknown_10_ = 0;
    windowEntry.unknown_e_ = 0;
    windowEntry.unknown_12_0_ = 0;
    windowEntry.unknown_12_4_ = 0;
    windowEntry.unknown_13_ = 0;
    windowEntry.unknown_14_ = 0;
    windowEntry.unknown_15_ = 0;
    windowEntry.unknown_8_ = params[0].ToInt();
    windowEntry.unknown_a_ = params[1].ToInt();
    windowEntry.unknown_c_ = params[2].ToInt();
    windowEntry.unknown_e_ = params[3].ToInt();
    windowEntry.unknown_10_ = params[4].ToInt();
    windowEntry.unknown_12_0_ = params[5].ToInt();
    windowEntry.unknown_12_4_ = (unsigned char)params[6].ToInt() == 0;
    windowEntry.unknown_13_ = params[7].ToInt();
    windowEntry.unknown_14_ = params[8].ToInt();
    if (windowEntry.unknown_13_) windowEntry.unknown_0_ = gMenuLayoutWindowScriptContext_02108ed8.unknown_0_->Allocate(windowEntry.unknown_13_ * 4);
    if (windowEntry.unknown_14_) windowEntry.unknown_4_ = gMenuLayoutWindowScriptContext_02108ed8.unknown_0_->Allocate(windowEntry.unknown_14_ * 4);
    AppendMenuLayoutWindowEntry_0207f018(gMenuLayoutWindowScriptContext_02108ed8.unknown_4_, &windowEntry);
    return 1;
}
