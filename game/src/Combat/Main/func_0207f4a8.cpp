#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8;

extern "C" void* GetMenuLayoutTextEntryByIndex_0207f700(unsigned char* textEntries, short index);

struct Struct_02108ee0 { void* unknown_0_; void* unknown_4_; };
extern struct Struct_02108ee0 gMenuLayoutTextScriptContext_02108ee0;

struct MenuLayoutTextEntryList_0207f12c {
    void* pEntries_0_;
    short count_4_;
};

struct Struct_0207f4a8 {
    char unknown_0_[0x18];
    short unknown_18_;
    char unknown_1a_[2];
    short unknown_1c_;
    char unknown_1e_[2];
    short unknown_20_;
    char unknown_22_[2];
    short unknown_24_;
};

// USA: RunSetMenuLayoutTextEntryLinksCommand_0207f4a8
extern "C" ARM int RunSetMenuLayoutTextEntryLinksCommand_0207f4a8(struct Struct_0201c1c8* params) {
    struct MenuLayoutTextEntryList_0207f12c* textEntries = (struct MenuLayoutTextEntryList_0207f12c*)gMenuLayoutTextScriptContext_02108ee0.unknown_4_;
    struct Struct_0207f4a8* textEntry = (struct Struct_0207f4a8*)GetMenuLayoutTextEntryByIndex_0207f700((unsigned char*)textEntries, (short)(textEntries->count_4_ - 1));
    if (textEntry != NULL) {
        textEntry->unknown_18_ = ((Script::Parameter*)params)->ToInt();
        textEntry->unknown_1c_ = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 8)))->ToInt();
        textEntry->unknown_20_ = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 0x10)))->ToInt();
        textEntry->unknown_24_ = ((Script::Parameter*)((struct Struct_0201c1c8*)((char*)params + 0x18)))->ToInt();
    }
    return 1;
}
