#include <globaldefs.h>

extern "C" int FindPartyMemberPanel_ov000_02161318(void *battleUI, int memberIndex);

enum { Enum_ov000_02161300_14176 = 0x3760 };

// USA: func_ov000_02161300
extern "C" ARM void func_ov000_02161300(void *arg0, int arg1) {
    if (FindPartyMemberPanel_ov000_02161318((char*)arg0 + Enum_ov000_02161300_14176, arg1) == 0) {
        return;
    }
}
