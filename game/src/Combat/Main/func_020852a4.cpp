#include <globaldefs.h>

extern signed char gWalkingHPRecoveryRecordIndices_020e8b49[];
extern signed char gWalkingHPRecoveryBattleParamIndices_020e8b48[];

// USA: CountWalkingHPRecoveryEquipment_020852a4
extern "C" ARM int CountWalkingHPRecoveryEquipment_020852a4(unsigned char* memberData) {
    int count;
    int i = 0;
    count = i;
    signed char battleParamIndex;
    while ((battleParamIndex = gWalkingHPRecoveryBattleParamIndices_020e8b48[i * 2]) != -1) {
        signed char recordIndex = gWalkingHPRecoveryRecordIndices_020e8b49[i + i];
        if (*(short*)(memberData + (recordIndex << 5) + 0x1ac) > 0) {
            int effectFlags = *(int*)(memberData + battleParamIndex * 0x2c + 0x2f4);
            if ((unsigned int)(effectFlags << 17) >> 31) {
                count++;
            }
        }
        i++;
    }
    return count;
}
