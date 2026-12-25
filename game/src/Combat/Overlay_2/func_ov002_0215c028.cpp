#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/CharacterCreationUI.h"

enum { Enum_ov002_0215c028_3784 = 0xec8, Enum_ov002_0215c028_7120 = 0x1bd0, Enum_ov002_0215c028_2400 = 0x960, Enum_ov002_0215c028_40 = 40 };

namespace {
struct Struct_ov002_0215c028 {
    unsigned char unknown_0_[Enum_ov002_0215c028_3784];
    Struct_ov023_021d9c7c unknown_ec8_;
    unsigned char unknown_f84_[Enum_ov002_0215c028_7120 - Enum_ov002_0215c028_3784 - sizeof(Struct_ov023_021d9c7c)];
    char* unknown_1bd0_;
};
}

extern "C" void SetNextTextWindow_ov002_0215be00(void*, int, short, short);
extern "C" int GetMessageWindow_020421a0();
extern "C" void UpdateTextWindowManager_0205d0e0(void*, int);
struct TextWindowManager_0205def8;
extern "C" void SetTextWindowVisible_0205def8(TextWindowManager_0205def8*, int, int);
extern const char gBlankMessageText_ov002_0216d26c[];
extern "C" void func_02046608(void*, int, int, int, int, int, unsigned char);
extern "C" int AppendHorizontalLineTag_02041cc0(char*, int);
extern "C" void OpenTextWindow_0205d304(void*, const char*, int, unsigned char, unsigned char, unsigned char, void*
                            , unsigned char
);

// USA: func_ov002_0215c028
// JPN: func_ov002_0215d12c
extern "C" ARM void func_ov002_0215c028(char* arg0) {
    Struct_ov002_0215c028* var0 = ((Struct_ov002_0215c028*)(arg0));
    SetNextTextWindow_ov002_0215be00(var0, Enum_ov002_0215c028_40, 0x15, 0x13);
    void* var1 = ((void*)(GetMessageWindow_020421a0()));
    memset(var0->unknown_1bd0_, 0, Enum_ov002_0215c028_2400);
    func_02046608(var1, 8, ((int)(gBlankMessageText_ov002_0216d26c)), ((int)(var0->unknown_1bd0_)), 0x100, 0, 0);
    AppendHorizontalLineTag_02041cc0(var0->unknown_1bd0_, 0x11);
    OpenTextWindow_0205d304(&var0->unknown_ec8_, var0->unknown_1bd0_, 0, 0, 0, 1, 0
                 , 0
    );
    UpdateTextWindowManager_0205d0e0(&var0->unknown_ec8_, 4);
    SetTextWindowVisible_0205def8(((TextWindowManager_0205def8*)(&var0->unknown_ec8_)), 0, Enum_ov002_0215c028_40);
}
