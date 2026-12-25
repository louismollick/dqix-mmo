#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/CharacterCreationUI.h"
#include "Resource/StringList.h"

struct TextWindowManager_0205d304;
extern "C" void OpenTextWindow_0205d304(TextWindowManager_0205d304* windowManager, const char* text, int arg2,
                            unsigned char isVerticallyCentered, unsigned char hasPageArrows,
                            unsigned char isSizedToText, void* margins
#if !defined(jpn)
                            , unsigned char font
#endif
);

// USA: 021d9da4; JPN: 021da63c.
extern "C" ARM void func_ov023_021d9da4(void* arg0) {
    CompanionCreationMenu_ov009_021842a0* var0 = (CompanionCreationMenu_ov009_021842a0*)arg0;
#if defined(jpn)
    var0->windowManagers_1f8_[1].unknown_a0_[0] = 0xa;
    var0->windowManagers_1f8_[1].unknown_a0_[1] = 2;
    var0->windowManagers_1f8_[1].unknown_a0_[2] = 0xb;
    var0->windowManagers_1f8_[1].unknown_a0_[3] = 4;
    var0->windowManagers_1f8_[1].unknown_a0_[4] = 0;
    var0->windowManagers_1f8_[1].unknown_a0_[5] = 2;
    var0->windowManagers_1f8_[1].unknown_a0_[6] = 0x11;
    var0->windowManagers_1f8_[1].unknown_a0_[7] = 0x10;
    var0->windowManagers_1f8_[1].unknown_b1_ = 3;
    var0->windowManagers_1f8_[1].unknown_b7_ = 0xa;
    var0->windowManagers_1f8_[1].unknown_b5_ = 1;
    var0->windowManagers_1f8_[1].unknown_b6_ = 1;
    memset(var0->pTextBuffer_f8_, 0, 0x800);
    int var1 = ((int)((StringList*)(&var0->stringList_e0_))->GetString(0x4274));
    sprintf(var0->pTextBuffer_f8_, (const char*)var1);
    OpenTextWindow_0205d304((TextWindowManager_0205d304*)&var0->windowManagers_1f8_[1], var0->pTextBuffer_f8_, 0, 0, 0, 0, 0);
#else
    Struct_ov023_021d9c7c* var2 = &var0->windowManagers_1f8_[1];
    var2->unknown_a0_[0] = 0xa;
    var2->unknown_a0_[1] = 2;
    var2->unknown_a0_[2] = 0xb;
    var2->unknown_a0_[3] = 4;
    var2->unknown_a0_[4] = 0;
    var2->unknown_a0_[5] = 2;
    var2->unknown_a0_[6] = 0x11;
    var2->unknown_a0_[7] = 0x10;
    var2->unknown_b1_ = 3;
    var2->unknown_b7_ = 0xa;
    var2->unknown_b5_ = 1;
    var2->unknown_b6_ = 1;
    char* var3 = var0->pTextBuffer_f8_;
    memset(var3, 0, 0x960);
    int var4 = ((int)((StringList*)(&var0->stringList_e0_))->GetString(0x4274));
    sprintf(var3, (const char*)var4);
    OpenTextWindow_0205d304((TextWindowManager_0205d304*)var2, var3, 0, 0, 0, 0, 0, 0);
#endif
}
