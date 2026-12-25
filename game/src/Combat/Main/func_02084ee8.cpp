#include <globaldefs.h>

struct Struct_02084e78 {
    unsigned int blockChance_0_0_ : 10;
    unsigned int evasionChance_1_2_ : 10;
    unsigned int critRate_2_4_ : 10;
};

// USA: GetEquipmentBlockChance_02084ee8
extern "C" ARM float GetEquipmentBlockChance_02084ee8(void* memberData) {
    float blockChance = 0.0f;
    int i = 0;
    while (i < 0xb) {
        char* slotBase = (char*)memberData + (i << 5);
        if (*(short*)(slotBase + 0x1ac) > 0) {
            char* equipData = *(char**)(slotBase + 0x194);
            struct Struct_02084e78* chances = (struct Struct_02084e78*)(equipData + 0xc);
            unsigned int blockValue = chances->blockChance_0_0_;
            blockChance = blockChance + ((float)blockValue / 10.0f);
        }
        i++;
    }
    return blockChance;
}
