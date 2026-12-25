#include "Memory/SafeAllocator.h"
#include <globaldefs.h>

#if defined(jpn)
#define RG(u, j) (j)
#else
#define RG(u, j) (u)
#endif

struct YesNoWindow_020e2490;
struct VRAMBackup_020e1368;
struct VRAMBackup_020e1374;

extern "C" void InitYesNoWindow_020e2490(YesNoWindow_020e2490 *yesNoWindow, int isSubScreen,
                                                                                          int displayWindowIndex, void *spriteList, SafeAllocator *allocator,
                                                                                          int maxSpriteCount, unsigned char firstOAMIndex);
extern "C" void SetVRAMBackupSource_020e1368(VRAMBackup_020e1368 *backup, unsigned int offset, unsigned int size,
                                                                    unsigned char vramArea);
extern "C" void SetVRAMBackupDestination_020e1374(VRAMBackup_020e1374 *backup, unsigned int offset, unsigned int size, int vramArea);

// USA: AllocateFieldMenuBuffers_ov002_02154d40
extern "C" ARM void AllocateFieldMenuBuffers_ov002_02154d40(char *menu, SafeAllocator *allocator) {
    if (allocator == NULL) return;
    ((SafeAllocator *) (menu + RG(0x810, 0x774)))->CreateTypeA(allocator->Allocate(0x3c00), 0x3c00);
    ((SafeAllocator *) (menu + RG(0x83c, 0x7a0)))->CreateTypeA(allocator->Allocate(RG(0x5400, 0x4000)), RG(0x5400, 0x4000));
    ((SafeAllocator *) (menu + RG(0x828, 0x78c)))->CreateTypeA(allocator->Allocate(0xd400), 0xd400);
    ((SafeAllocator *) (menu + RG(0x850, 0x7b4)))->CreateTypeA(allocator->Allocate(0x4c00), 0x4c00);
    ((SafeAllocator *) (menu + RG(0x864, 0x7c8)))->CreateTypeA(allocator->Allocate(0x9400), 0x9400);
    ((SafeAllocator *) (menu + RG(0x878, 0x7dc)))->CreateTypeA(allocator->Allocate(0x800), 0x800);
    ((SafeAllocator *) (menu + RG(0x88c, 0x7f0)))->CreateTypeA(allocator->Allocate(0x580), 0x580);
    ((SafeAllocator *) (menu + RG(0x8a0, 0x804)))->CreateTypeA(allocator->Allocate(0x533), 0x533);
    *(void **) (menu + RG(0x1a64, 0x19bc)) = allocator->Allocate(RG(0x6b8, 0x6e0));
    *(void **) (menu + RG(0x1a68, 0x19c0)) = allocator->Allocate(0x54);
    *(void **) (menu + RG(0x1a6c, 0x19c4)) = allocator->Allocate(8);
    *(void **) (menu + RG(0x1bd4, 0x1a9c)) = allocator->Allocate(RG(0x960, 0x800));
    *(void **) (menu + 0)      = allocator->Allocate(0x24);
    *(void **) (menu + 4)      = allocator->Allocate(0x24);
    InitYesNoWindow_020e2490(*(YesNoWindow_020e2490 **) (menu + 0), 0, 0, 0,
                                                                              allocator, 0xc, 0x40);
    InitYesNoWindow_020e2490(*(YesNoWindow_020e2490 **) (menu + 4), 0, 1,
                                                                              *(void **) (menu + RG(0x1a6c, 0x19c4)), allocator, RG(4, 3), 0x60);
    char *yesNoBuffer = *(char **) (*(char **) (menu + 0) + 0xc);
    SetVRAMBackupSource_020e1368((VRAMBackup_020e1368 *) (yesNoBuffer + 0xc), 0, 0x3000, 5);
    SetVRAMBackupDestination_020e1374((VRAMBackup_020e1374 *) (yesNoBuffer + 0xc), 0x3800, 0x3000, 4);
}
