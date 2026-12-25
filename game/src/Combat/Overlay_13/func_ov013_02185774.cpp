#include <globaldefs.h>
#include "Resource/MessageSystem.h"
#include "Resource/StringList.h"

struct Struct_0201099c_3;
extern "C" int GetMessageWindow_020421a0();

// USA: StartSkillPointAllocationMessage_ov013_02185774
extern "C" ARM void StartSkillPointAllocationMessage_ov013_02185774(void* allocationWindows) {
    unsigned char* allocationWindowsBytes = (unsigned char*)allocationWindows;
    MessageWindow_02021b84* messageWindow = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
    unsigned char state = allocationWindowsBytes[0x63c];
    if (state == 4) {
        StartMessage_0204500c(messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)(allocationWindowsBytes + 0x620)))->GetString(1000)), 0, 0xe3);
    } else if (state == 3) {
        StartMessage_0204500c(messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)(allocationWindowsBytes + 0x620)))->GetString(1001)), 0, 0xe3);
    } else if (state == 2) {
        StartMessage_0204500c(messageWindow, (const char*)((int)((StringList*)((Struct_0201099c_3*)(allocationWindowsBytes + 0x620)))->GetString(1002)), 0, 0xe3);
    }
    messageWindow->hasTextSound_19b2_ = 0;
    messageWindow->isOpen_998_ = 1;
}
