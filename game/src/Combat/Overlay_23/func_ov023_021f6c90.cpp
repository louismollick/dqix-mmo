#include <globaldefs.h>

struct Struct_ov023_021f6c90
{
    void* unknown_0_;
    int unknown_4_;
    unsigned int usedObjIndexBits_8_[2][4];
};

// USA: FindFreeOBJIndices_ov023_021f6c90
extern "C" ARM int FindFreeOBJIndices_ov023_021f6c90(Struct_ov023_021f6c90* objectList, int isSubScreen, unsigned int count)
{
    for (int i = 0; i < 0x80; i++)
    {
        int isFree = 1;
        unsigned int index = i;
        for (unsigned short j = 0; j < count; j++)
        {
            int wordIndex = index >> 2;
            int bitIndex = index & 3;
            if (objectList->usedObjIndexBits_8_[isSubScreen][wordIndex] & (1 << bitIndex))
            {
                isFree = 0;
                break;
            }
            index++;
        }
        if (isFree)
            return i;
    }
    return -1;
}
