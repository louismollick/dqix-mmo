#if defined(jpn)
#define R(j,u) (j)
#define data_ov001_02164ca4 data_ov001_02166270
#define data_ov028_021d9aa0 data_ov028_021da400
#define func_ov014_0218854c func_ov014_0218942c
#define func_ov014_021885bc func_ov014_0218948c
#define func_ov015_02191f04 func_ov015_02192a48
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>
#include "NitroSDK/Interrupts.h"

#if defined(jpn)
#define func_020c9be0 func_020cb6ac
#endif


extern char* gMultibootParent_ov027_021e33ec;

extern "C" ARM void func_ov027_021d9d5c(int arg0);
extern "C" ARM int func_ov027_021da8d4(void* arg0, void* arg1, unsigned int arg2, void* arg3);
extern "C" void* func_ov027_021dd638(void* arg0, void* arg1);
extern "C" ARM int func_ov027_021dd180(void* arg0, unsigned int arg1, void* arg2, unsigned int arg3);
extern "C" ARM int func_ov027_021dd3e0(void* arg0);
extern "C" ARM void func_ov027_021dd3f8(void* arg0, unsigned int arg1, unsigned int arg2, unsigned int arg3);
extern "C" ARM void func_020c9be0(void);
extern "C" int SendMultibootParentPacket_ov027_021dab00(int packetSize, int childMask, void* packet);

struct Struct_ov027_021d989c;
extern "C" ARM void func_ov027_021d989c(Struct_ov027_021d989c* arg0);

struct Struct_ov027_021d9940 {
    unsigned char kind_0_;
    unsigned short fileIndex_2_;
    unsigned short blockNumber_4_;
};

struct Struct_ov027_021d9940_2 {
    int unknown_0_;
    int size_4_;
    int filePosition_8_;
    unsigned char romAreaIndex_c_;
};

struct Struct_ov027_021d9940_3 {
    unsigned int romOffset_0_;
    unsigned int unknown_4_;
    unsigned int unknown_8_;
    unsigned int state_c_;
};

#pragma optimize_for_size off
// USA: SendMultibootFileBlock_ov027_021d9940
extern "C" ARM int SendMultibootFileBlock_ov027_021d9940(void) {
    if (*(unsigned char*)(gMultibootParent_ov027_021e33ec + 0x1524) == 0) {
        return 0x15;
    }

    unsigned char checkedCount = 0;
    unsigned char nextFileIndex;
    for (;;) {
        *(unsigned char*)(gMultibootParent_ov027_021e33ec + 0x1525) =
            (unsigned char)((*(unsigned char*)(gMultibootParent_ov027_021e33ec + 0x1525) + 1) % 0x10);
        nextFileIndex = *(unsigned char*)(gMultibootParent_ov027_021e33ec + 0x1525);
        char* candidateSlot = gMultibootParent_ov027_021e33ec + nextFileIndex * 0x5d4;
        if (*(unsigned char*)(candidateSlot + 0x1d52) != 0 && *(unsigned short*)(candidateSlot + 0x1d4c) != 0) {
            break;
        }
        checkedCount = (checkedCount + 1) & 0xff;
        if (checkedCount >= 0x10) break;
    }
    if (checkedCount == 0x10) {
        return 0x15;
    }
    func_ov027_021d9d5c(nextFileIndex);

    char* parent = gMultibootParent_ov027_021e33ec;
    unsigned char fileIndex = *(unsigned char*)(parent + 0x1525);
    int slotOffset = fileIndex * 0x5d4;
    Struct_ov027_021d9940_2 block;
    unsigned short blockNumber = *(unsigned short*)(parent + slotOffset + 0x1d48);
    if (!func_ov027_021da8d4(&block, parent + 0x1d2c + slotOffset, blockNumber, parent + 0x1788 + slotOffset)) {
        return 0x15;
    }

    Struct_ov027_021d9940 packetHeader;
    packetHeader.kind_0_ = 4;
    unsigned char headerFileIndex = *(unsigned char*)(gMultibootParent_ov027_021e33ec + 0x1525);
    packetHeader.fileIndex_2_ = headerFileIndex;
    headerFileIndex = *(unsigned char*)(gMultibootParent_ov027_021e33ec + 0x1525);
    packetHeader.blockNumber_4_ = *(unsigned short*)(gMultibootParent_ov027_021e33ec + headerFileIndex * 0x5d4 + 0x1d48);
    void* packetBody = func_ov027_021dd638(&packetHeader, gMultibootParent_ov027_021e33ec);

    unsigned char romAreaIndex = block.romAreaIndex_c_;
    unsigned char sourceFileIndex = *(unsigned char*)(gMultibootParent_ov027_021e33ec + 0x1525);
    int blockFilePosition = block.filePosition_8_;
    int blockSize = block.size_4_;
    char* fileSlot = gMultibootParent_ov027_021e33ec + sourceFileIndex * 0x5d4;
    void** romAreaOffsets = *(void***)(fileSlot + 0x1000 + 0xd58);
    int romAreaFilePosition = *(int*)(fileSlot + romAreaIndex * 4 + 0x1000 + 0xd2c);
    int romOffset = (blockFilePosition - romAreaFilePosition) + (int)romAreaOffsets[romAreaIndex];
    void* segmentCache = *(void**)(fileSlot + 0x1000 + 0xd54);
    if (!func_ov027_021dd180(segmentCache, romOffset, packetBody, blockSize)) {
        char* readJob = gMultibootParent_ov027_021e33ec + 0x7ce0;
        if (func_ov027_021dd3e0(readJob)) {
            goto fail;
        }
        if (*(int*)segmentCache != 0) {
            *(int*)segmentCache -= 1;
            goto fail;
        }
        Struct_ov027_021d9940_3* cachedRanges = (Struct_ov027_021d9940_3*)((char*)segmentCache + 0x30);
        Struct_ov027_021d9940_3* rangeToReplace = 0;
        int rangeIndex = 0;
        Struct_ov027_021d9940_3* range = cachedRanges;
        do {
            if (cachedRanges[rangeIndex].state_c_ == 2) {
                if (rangeToReplace == 0 || rangeToReplace->romOffset_0_ > cachedRanges[rangeIndex].romOffset_0_) {
                    rangeToReplace = range;
                }
            }
            range++;
            rangeIndex++;
        } while (rangeIndex < 4);
        if (rangeToReplace == 0) {
            func_020c9be0();
        }
        *(int*)segmentCache = 2;
        rangeToReplace->state_c_ = 1;
        rangeToReplace->romOffset_0_ = romOffset & ~0x1f;
        *(void**)(readJob + 0x10) = rangeToReplace;
        *(void**)(readJob + 0x14) = segmentCache;
        func_ov027_021dd3f8(readJob, (unsigned int)&func_ov027_021d989c, 0, 4);
        goto fail;
    fail:
        return 0x15;
    }

    unsigned short childMask = *(unsigned short*)(gMultibootParent_ov027_021e33ec +
        (*(unsigned char*)(gMultibootParent_ov027_021e33ec + 0x1525)) * 0x5d4 + 0x1d4c);
    return SendMultibootParentPacket_ov027_021dab00(block.size_4_ + 6, childMask, gMultibootParent_ov027_021e33ec);
}
