#include <globaldefs.h>
#include "World/ZoneChest.h"
#include "World/Zone3DTypes.h"

#if defined(jpn)
#define func_0205ec34 func_0205ff20
#endif


extern "C" void* func_0205ec34();

// USA: OpenDoorsByMask_02018c74
extern "C" ARM void OpenDoorsByMask_02018c74(Zone3D* zone, unsigned int openDoorMask) {
    func_0205ec34();
    int i;
    for (i = 0; i < 16; i++) {
        if (openDoorMask & (1 << i)) {
            Struct_020134e0::Struct_02018300* door = func_02018c20(zone, i);
            if (door) {
                if (!(door->typeData_2c_.unknown1_0_.unknown_2_4_ & 8)) {
                    door->typeData_2c_.unknown1_0_.unknown_2_4_ = door->typeData_2c_.unknown1_0_.unknown_2_4_ | 0x101;
                }
                OpenDoor_02018300(zone, door, 0, 0, 0);
            }
        }
    }
    (*(unsigned char*)(zone->unk_276c + 0xb2)) = 0;
}
