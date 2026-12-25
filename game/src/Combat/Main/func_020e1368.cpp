#include <globaldefs.h>

struct VRAMBackup_020e1368 {
    unsigned int sourceOffset_0_;
    unsigned int sourceSize_4_;
    unsigned char sourceArea_8_;
};

// USA: SetVRAMBackupSource_020e1368
extern "C" ARM void SetVRAMBackupSource_020e1368(VRAMBackup_020e1368* backup, unsigned int offset, unsigned int size, unsigned char vramArea) {
    backup->sourceOffset_0_ = offset;
    backup->sourceSize_4_ = size;
    backup->sourceArea_8_ = vramArea;
}
