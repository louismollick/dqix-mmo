#include <globaldefs.h>
#include "Resource/StringList.h"

struct Struct_0201099c_3;

extern "C" int AppendText_02042058(char *buffer, const char *text);

struct Struct_ov002_02160004 {
    char unknown_0_[0x6c];
    int cursorColumn_6c_;
    int unknown_70_;
};

#if defined(jpn)
#define RG(usa, jpn) (jpn)
#else
#define RG(usa, jpn) (usa)
#endif

// USA: BuildTacticsDescriptionWindowText_ov002_02160004
extern "C" ARM void BuildTacticsDescriptionWindowText_ov002_02160004(char *menu, char *arg1) {
    if (arg1 == NULL) {
        return;
    }

    struct Struct_ov002_02160004 *windowManager = (struct Struct_ov002_02160004 *) (menu + RG(0x2c8 + 0xc00, 0xe20));
    int *cursorCell      = &windowManager->cursorColumn_6c_;
    short row   = cursorCell[1];
    short column    = cursorCell[0];
    if (row == *(signed char *) (menu + RG(0x1c00 + 0x73, 0x1b00 + 0x37))) {
        return;
    }

    int description = ((int)((StringList*)((struct Struct_0201099c_3 *) (menu + RG(0x20, 8))))->GetString((short) (column + 0xfbe)));
    AppendText_02042058(arg1, (const char *) description);
}
