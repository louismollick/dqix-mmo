#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021e6208_12 = 0x4 };
#else
enum { Enum_ov025_021e6208_12 = 0xc };
#endif

extern int data_ov025_021ef988;
extern "C" void ResetResultDisplaySettings_ov025_021e3084(void* settings);

// USA: RunBACTResetResultDisplaySettingsCommand_ov025_021e6208
extern "C" ARM int RunBACTResetResultDisplaySettingsCommand_ov025_021e6208(void* command, int action) {
    char* state = *(char**)((char*)&data_ov025_021ef988 + Enum_ov025_021e6208_12);
    ResetResultDisplaySettings_ov025_021e3084(state + 0x540);
    *(int*)(state + 0x540) = action;
    return 1;
}
