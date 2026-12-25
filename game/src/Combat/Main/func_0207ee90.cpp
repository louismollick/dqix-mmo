#include <globaldefs.h>
#include "Resource/Script.h"

struct Struct_0201c1c8 { int unknown_0_; int unknown_4_; };
extern "C" void* GetMenuLayoutWindowEntryByIndex_0207f100(unsigned char* windowEntries, short index);

struct MenuLayoutWindowEntry_0207ee90 {
    unsigned short* pTextIds_0_;
    unsigned char unknown_4_[0xf];
    unsigned char textCount_13_;
};
struct MenuLayoutWindowEntryList_0207ee90_2 {
    struct MenuLayoutWindowEntry_0207ee90* pEntries_0_;
    short count_4_;
    short unknown_6_;
};
extern void* gMenuLayoutWindowScriptContext_02108ed8[2];

// USA: RunSetMenuLayoutWindowTextIdsCommand_0207ee90
extern "C" ARM int RunSetMenuLayoutWindowTextIdsCommand_0207ee90(struct Struct_0201c1c8* params) {
    struct MenuLayoutWindowEntryList_0207ee90_2* windowEntries = (struct MenuLayoutWindowEntryList_0207ee90_2*)gMenuLayoutWindowScriptContext_02108ed8[1];
    struct MenuLayoutWindowEntry_0207ee90* windowEntry = (struct MenuLayoutWindowEntry_0207ee90*)GetMenuLayoutWindowEntryByIndex_0207f100((unsigned char*)windowEntries, (short)(windowEntries->count_4_ - 1));
    unsigned short* textIds = windowEntry->pTextIds_0_;
    unsigned char i = 0;
    while (i < windowEntry->textCount_13_) {
        textIds[i] = (unsigned short)((Script::Parameter*)params)->ToInt();
        params++;
        i++;
    }
    return 1;
}
