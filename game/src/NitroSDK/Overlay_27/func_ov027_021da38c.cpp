#include <globaldefs.h>
#include "NitroSDK/Interrupts.h"
#include "NitroSDK/Memory.h"

extern "C" int func_ov027_021dd0ac(void);
extern "C" int func_ov027_021da808(void* arg0, void* arg1);
extern "C" void func_ov027_021dab84(void* arg0, void* arg1, int arg2);
extern "C" void func_ov027_021da61c(void* arg0, void* arg1);
struct Struct_ov027_021da38c;
extern "C" void func_ov027_021dadac(Struct_ov027_021da38c* arg0);
extern "C" int IsMultibootWorkerStarted_ov027_021dd3b0(void);
extern "C" void func_ov027_021dd3cc(void* arg0);
extern "C" void func_ov027_021dd330(void* arg0, unsigned int arg1);

extern unsigned char* gMultibootParent_ov027_021e33ec;
extern unsigned char data_ov027_021dd924;

// USA: RegisterMultibootFile_ov027_021da38c
extern "C" ARM int RegisterMultibootFile_ov027_021da38c(void* fileInfo, void* segmentBuffer) {
    unsigned char freeSlotIndex = 0xff;
    int priorState = DisableIRQInterrupts();
    if (!func_ov027_021dd0ac()) {
        SetIRQInterruptState(priorState);
        return 0;
    }

    unsigned char fileCount = gMultibootParent_ov027_021e33ec[0x1524];
    if (fileCount + 1 > 0x10) {
        SetIRQInterruptState(priorState);
        return 0;
    }

    unsigned char slotIndex = 0;
    do {
        unsigned char* fileSlot = gMultibootParent_ov027_021e33ec + slotIndex * 0x5d4;
        fileSlot = fileSlot + 0x1000;
        if (*(int*)(fileSlot + 0xd40) == (int)fileInfo) {
            SetIRQInterruptState(priorState);
            return 0;
        }
        if (fileSlot[0xd52] == 0) {
            freeSlotIndex = slotIndex;
            break;
        }
        slotIndex++;
    } while (slotIndex < 0x10);
    if (slotIndex == 0x10) {
        SetIRQInterruptState(priorState);
        return 0;
    }

    int slotOffset = freeSlotIndex * 0x5d4;
    *(int*)(gMultibootParent_ov027_021e33ec + slotOffset + 0x1000 + 0xd40) = (int)fileInfo;

    unsigned char* romInfo = gMultibootParent_ov027_021e33ec + 0x1788 + slotOffset;
    func_ov027_021da61c(romInfo, segmentBuffer);
    VectorizedInvertedMemcpy((char*)fileInfo + 0x1c, romInfo + 0xc4, 0x20);

    if (!func_ov027_021da808(gMultibootParent_ov027_021e33ec + 0x1d2c + slotOffset, romInfo)) {
        SetIRQInterruptState(priorState);
        return 0;
    }

    func_ov027_021dab84(gMultibootParent_ov027_021e33ec + 0x186c + slotOffset, fileInfo, (int)(gMultibootParent_ov027_021e33ec + 0x1300));

    (gMultibootParent_ov027_021e33ec + slotOffset + 0x1000)[0xd21] = freeSlotIndex;

    func_ov027_021dadac((Struct_ov027_021da38c*)(gMultibootParent_ov027_021e33ec + 0x186c + slotOffset));

    unsigned char fileNumber = data_ov027_021dd924;
    unsigned char nextFileNumber = fileNumber + 1;
    char* segmentCache = (char*)segmentBuffer + 0x1e8;
    char* romAreaOffsets = (char*)segmentBuffer + 0x258;
    (gMultibootParent_ov027_021e33ec + slotOffset + 0x1000)[0xd1f] = fileNumber;
    *(unsigned short*)(gMultibootParent_ov027_021e33ec + slotOffset + 0x1d00 + 0x4e) = 1;

    *(void**)(gMultibootParent_ov027_021e33ec + slotOffset + 0x1000 + 0xd44) = segmentBuffer;
    *(char**)(gMultibootParent_ov027_021e33ec + slotOffset + 0x1000 + 0xd54) = segmentCache;
    *(char**)(gMultibootParent_ov027_021e33ec + slotOffset + 0x1000 + 0xd58) = romAreaOffsets;
    data_ov027_021dd924 = nextFileNumber;

    char* slotSegmentCache = *(char**)(gMultibootParent_ov027_021e33ec + slotOffset + 0x1000 + 0xd54);
    if (*(int*)(slotSegmentCache + 0x6c) != 0) {
        if (!IsMultibootWorkerStarted_ov027_021dd3b0()) {
            func_ov027_021dd3cc(gMultibootParent_ov027_021e33ec + 0x7ce0);
            func_ov027_021dd330(gMultibootParent_ov027_021e33ec + 0x74e0, 0x800);
        }
    }

    (gMultibootParent_ov027_021e33ec + slotOffset + 0x1000)[0xd52] = 1;
    gMultibootParent_ov027_021e33ec[0x1524]++;

    SetIRQInterruptState(priorState);
    return 1;
}
