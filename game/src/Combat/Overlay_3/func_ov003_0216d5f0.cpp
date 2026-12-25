#include <globaldefs.h>
#include "World/Object3D.h"
enum { Enum_ov003_0216d5f0_1000 = 0x3e8, Enum_ov003_0216d5f0_4924 = 0x133c, Enum_ov003_0216d5f0_3868 = 0xf1c };

extern "C" void func_ov003_02173ef4(void* arg0);

// USA: DrawInnReception3D_ov003_0216d5f0
extern "C" ARM void DrawInnReception3D_ov003_0216d5f0(char* receptionBytes) {
    if (*(unsigned char*)(receptionBytes + 0x1000 + Enum_ov003_0216d5f0_1000) != 0) {
        ((Object3D*)(receptionBytes + Enum_ov003_0216d5f0_4924))->Draw(1);
    }
    if (*(short*)(receptionBytes + 0x4) == 5 && *(short*)(receptionBytes + 0x6) == 6) {
        func_ov003_02173ef4(receptionBytes + Enum_ov003_0216d5f0_3868);
    }
}
