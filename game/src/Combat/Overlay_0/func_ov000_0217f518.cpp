#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/StringList.h"

extern "C" void ClearSpriteText_0203c198(char* spriteText);
extern "C" int IsPanelMemberIncapacitated_ov000_021719f8(int* panel);
extern "C" void __clear(void* arg0, int arg1);
extern "C" int PickIncapacitatedPanelStatusText_ov000_02171a74(void* panel, char* statusText);
struct Struct_0203c108_3;
extern "C" void SetSpriteText_0203c108(struct Struct_0203c108_3* spriteText, char* text);
extern "C" void func_ov000_02170ffc(void* arg0);

// USA: ClearPanelCommand_ov000_0217f518
extern "C" ARM void ClearPanelCommand_ov000_0217f518(char* panel) {
    char statusText[0x80];
    memset(panel + 0x10, 0, 8);
    *(unsigned char*)(panel + 0x10) = 0xd;
    *(unsigned char*)(panel + 0x18) = 0;
    *(unsigned char*)(panel + 0x1c) = 0;
    *(char*)(panel + 0x1d) = -1;
    *(char*)(panel + 0x20) = -1;
    *(short*)(panel + 0x1e) = -1;
    *(char*)(panel + 0x22) = -1;
    *(char*)(panel + 0x21) = -1;
    *(short*)(panel + 0x2c) = -1;
    *(char*)(panel + 0x2e) = -1;
    *(short*)(panel + 0x26) = 0;
    ClearSpriteText_0203c198(panel + 0x50);
    *(char*)(panel + 0x43d) = -1;
    if (IsPanelMemberIncapacitated_ov000_021719f8((int*)panel)) {
        __clear(statusText, 0x80);
        int statusStringIndex = PickIncapacitatedPanelStatusText_ov000_02171a74(panel, statusText);
        if (statusStringIndex >= 0) {
            SetSpriteText_0203c108((struct Struct_0203c108_3*)(panel + 0x50), statusText);
        }
        *(unsigned char*)(panel + 0x10) = 0x64;
    }
    func_ov000_02170ffc(panel);
}
