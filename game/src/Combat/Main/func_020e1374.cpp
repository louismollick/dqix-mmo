#include <globaldefs.h>

struct VRAMBackup_020e1374 {
    char unknown_0_[0xc];
    unsigned int destinationOffset_c_;
    unsigned int destinationSize_10_;
    unsigned char destinationArea_14_;
};

// USA: SetVRAMBackupDestination_020e1374
extern "C" ARM void SetVRAMBackupDestination_020e1374(struct VRAMBackup_020e1374* backup, unsigned int offset, unsigned int size, int vramArea) {
    backup->destinationOffset_c_ = offset;
    backup->destinationSize_10_ = size;
    backup->destinationArea_14_ = (unsigned char)vramArea;
}
