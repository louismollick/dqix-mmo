#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

struct Struct_ov025_021e88d8 {
    int loadTaskId_0_;
    short effectId_4_;
    short effectFileNumber_6_;
    unsigned char effectNameKind_8_;
    unsigned char loadState_9_;
};

struct Struct_ov000_0216fe48;

extern int data_ov025_021ef990;

extern "C" void ClearResultDisplays_ov025_021ebab4(char* resultDisplays);
extern "C" void func_ov025_021ed124(unsigned char* arg0);
extern "C" void func_ov000_0216fe48(struct Struct_ov000_0216fe48* arg0);
extern "C" void ClearBattleEffectLoad_ov025_021e8a20(struct Struct_ov025_021e88d8* effectLoad);

// USA: ResetBACTResources_ov025_021e88d8
extern "C" ARM void ResetBACTResources_ov025_021e88d8(void* bactResources) {
    char* bactResourceBytes = (char*)bactResources;

    *(int*)(bactResourceBytes + 0) = 0;
    *(int*)(bactResourceBytes + 4) = 0;
    data_ov025_021ef990 = 0;

    for (int i = 0; i < 4; i++) {
        *(int*)(bactResourceBytes + 0x10 + i * 4) = 0;
        *(int*)(bactResourceBytes + 0x20 + i * 4) = 0;
    }

    for (int i = 0; i < 3; i++) {
        SafeAllocator* allocator = (SafeAllocator*)(bactResourceBytes + 0x34) + i;
        allocator->ResetAllocatorPointer();
        void* textureArena = bactResourceBytes + 0x70 + i * 0x70;
        *(int*)(bactResourceBytes + 0x10 + (i + 1) * 4) = (int)allocator;
        *(int*)(bactResourceBytes + 0x20 + (i + 1) * 4) = (int)textureArena;
    }

    bactResourceBytes[0x30] = 0;
    *(int*)(bactResourceBytes + 0x1d8) = 0;
    *(short*)(bactResourceBytes + 0x21c) = 1;
    *(short*)(bactResourceBytes + 0x21e) = 0;
    *(int*)(bactResourceBytes + 0x224) = 0;
    ClearResultDisplays_ov025_021ebab4(bactResourceBytes + 0x22c);

    func_ov025_021ed124((unsigned char*)(bactResourceBytes + 0x5e8));

    func_ov000_0216fe48((struct Struct_ov000_0216fe48*)(bactResourceBytes + 0x798));

    bactResourceBytes[0x83c] = 0;
    bactResourceBytes[0x87c] = 0;
    *(int*)(bactResourceBytes + 0x880) = -1;
    *(int*)(bactResourceBytes + 0x884) = 0;
    *(short*)(bactResourceBytes + 0x57c) = 0;
    *(short*)(bactResourceBytes + 0x57e) = 0;
    *(short*)(bactResourceBytes + 0x580) = 0x333;
    bactResourceBytes[0x582] = 0;

    struct Struct_ov025_021e88d8* entry = (struct Struct_ov025_021e88d8*)(bactResourceBytes + 0x594);
    for (unsigned char i = 0; i < 4; i++, entry++) {
        ClearBattleEffectLoad_ov025_021e8a20(entry);
    }

    bactResourceBytes[0x5c5] = 0;
    bactResourceBytes[0x5c6] = 0;
    *(int*)(bactResourceBytes + 0xc) = 0;
    *(int*)(bactResourceBytes + 0x228) = 0;
    *(short*)(bactResourceBytes + 0x5c8) = 0xff;
    *(short*)(bactResourceBytes + 0x5ce) = 0;
}
