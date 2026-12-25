#include <globaldefs.h>

extern "C" void RecordErrorCode_0209953c(unsigned short);

struct Struct_02018300_2 {
    char unknown_0_[4];
    unsigned short openDoorMask_4_;
};

// USA: MarkActiveZoneDoorOpen_02028c64
extern "C" ARM void MarkActiveZoneDoorOpen_02028c64(struct Struct_02018300_2* activeZone, int doorIndex) {
    if (doorIndex < 0x10) {
        activeZone->openDoorMask_4_ |= 1 << doorIndex;
        return;
    }
    RecordErrorCode_0209953c(5);
}
