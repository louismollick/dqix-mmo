#include <globaldefs.h>

#define REGION_OFFSET_0 0x43e


extern "C" void* FindPartyMemberPanel_ov000_02161318(void* battleUI, int memberIndex);

// USA: func_ov000_02176054
extern "C" ARM void func_ov000_02176054(void* arg0) {
    int var0;
    for (var0 = 0; var0 < 4; var0++) {
        void* var1 = FindPartyMemberPanel_ov000_02161318(arg0, var0);
        if (var1 != 0) {
            *((char*)var1 + REGION_OFFSET_0) = 0;
        }
    }
}
