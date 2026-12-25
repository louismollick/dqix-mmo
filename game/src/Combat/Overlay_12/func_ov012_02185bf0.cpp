#include "Combat/TryApplyElemFields.h"
#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov012_02185bf0_172 = 0x90, Enum_ov012_02185bf0_884 = 0x344, Enum_ov012_02185bf0_2400 = 0x800 };
#else
enum { Enum_ov012_02185bf0_172 = 0xac, Enum_ov012_02185bf0_884 = 0x374, Enum_ov012_02185bf0_2400 = 0x960 };
#endif
#include "std_library_functions.h"

struct TextWindowManager_0205d81c;
struct TextWindow_0205d0e0;
extern "C" struct TextWindow_0205d0e0* FindTextWindow_0205d81c(struct TextWindowManager_0205d81c* windowManager, int windowId);

struct TextWindowManager_0205d5d0;
struct Struct_ov012_02185bf0;
typedef void (Struct_ov012_02185bf0::*Type_ov012_02185bf0)(void* dest, int alt);
extern Type_ov012_02185bf0 gNullMemberFunctionPointer_020e6d5c;

struct Struct_ov012_0218b088 { Type_ov012_02185bf0 textBuilders_0_[16]; };
extern struct Struct_ov012_0218b088 data_ov012_0218b088;

// USA: RebuildProfileWindowText_ov012_02185bf0
extern "C" ARM void RebuildProfileWindowText_ov012_02185bf0(char* profileMenu, int windowId, int hasCursorMark) {
    struct TextWindow_0205d0e0* window = FindTextWindow_0205d81c((struct TextWindowManager_0205d81c*)(profileMenu + Enum_ov012_02185bf0_172), windowId);
    if (window == 0) return;

    unsigned char* windowFlags = (unsigned char*)window + 0xc5;
    if (hasCursorMark) *windowFlags |= 0x40;
    else *windowFlags &= ~0x40;
    hasCursorMark = 0;

    if (*windowFlags & 2) hasCursorMark = 1;
    void* textBuffer = *(void**)(profileMenu + 0x1000 + Enum_ov012_02185bf0_884);
    memset(textBuffer, 0, Enum_ov012_02185bf0_2400);

    struct Struct_ov012_0218b088 builderTable = data_ov012_0218b088;
    Type_ov012_02185bf0 nullBuilder = gNullMemberFunctionPointer_020e6d5c;
    builderTable.textBuilders_0_[0] = nullBuilder;
    builderTable.textBuilders_0_[15] = nullBuilder;

    if (builderTable.textBuilders_0_[windowId] != 0)
        (((Struct_ov012_02185bf0*)profileMenu)->*builderTable.textBuilders_0_[windowId])(*(void**)(profileMenu + 0x1000 + Enum_ov012_02185bf0_884), hasCursorMark);

#if defined(jpn)
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)(profileMenu + Enum_ov012_02185bf0_172), windowId, *(int*)(profileMenu + 0x1000 + Enum_ov012_02185bf0_884), 0);
#else
    SetTextWindowText_0205d5d0((struct TextWindowManager_0205d5d0*)(profileMenu + Enum_ov012_02185bf0_172), windowId, *(int*)(profileMenu + 0x1000 + Enum_ov012_02185bf0_884), 0, 0);
#endif
}
