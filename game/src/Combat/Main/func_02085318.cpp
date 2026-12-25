#include <globaldefs.h>

extern signed char gWalkingMPRecoveryRecordIndices_020e8b5b[];
extern signed char gWalkingMPRecoveryBattleParamIndices_020e8b5a[];

// USA: CountWalkingMPRecoveryEquipment_02085318
extern "C" ARM int CountWalkingMPRecoveryEquipment_02085318(unsigned char* memberData) {
    int count;
    int i = 0;
    count = i;
    signed char battleParamIndex;
    while ((battleParamIndex = gWalkingMPRecoveryBattleParamIndices_020e8b5a[i * 2]) != -1) {
        signed char recordIndex = gWalkingMPRecoveryRecordIndices_020e8b5b[i + i];
        if (*(short*)(memberData + (recordIndex << 5) + 0x1ac) > 0) {
            int effectFlags = *(int*)(memberData + battleParamIndex * 0x2c + 0x2f4);
            if ((unsigned int)(effectFlags << 16) >> 31) {
                count++;
            }
        }
        i++;
    }
    return count;
}
