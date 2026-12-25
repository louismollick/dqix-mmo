#include <globaldefs.h>
// USA: GetEquipmentNameBuffer_0208349c
extern "C" ARM unsigned char* GetEquipmentNameBuffer_0208349c(unsigned char* memberData, int recordIndex) {
    unsigned char* nameBuffers[11];
    nameBuffers[0] = memberData + 0x570;
    nameBuffers[1] = memberData + 0x5a0;
    nameBuffers[2] = memberData + 0x56f;
    nameBuffers[3] = memberData + 0x56f;
    nameBuffers[4] = memberData + 0x56f;
    nameBuffers[5] = memberData + 0x5d0;
    nameBuffers[6] = memberData + 0x600;
    nameBuffers[7] = memberData + 0x630;
    nameBuffers[8] = memberData + 0x660;
    nameBuffers[9] = memberData + 0x690;
    nameBuffers[10] = memberData + 0x6c0;
    return nameBuffers[recordIndex];
}
