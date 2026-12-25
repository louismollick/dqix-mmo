#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

extern "C" void* func_ov011_021845f8(unsigned char* arg0, unsigned int arg1);
struct Struct_020a13c4;
extern "C" void ClearAccoladeTable_020a13c4(Struct_020a13c4* table);
struct Struct_02013fb4;
extern "C" void RunAccoladeTableScript_020a147c(void*, void*, Struct_02013fb4*, int, int, unsigned short, unsigned char);
extern "C" int GetEarnedAccoladeBits_020ac460(void* earnedBits);
extern "C" void __clear(void* arg0, int arg1);
struct AccoladeTable_020a15bc;
struct AccoladeEntry_020a15bc_2;
extern "C" AccoladeEntry_020a15bc_2* FindAccolade_020a15bc(AccoladeTable_020a15bc* table, int accoladeId);

extern void* data_ov004_021707c8;
extern char gAccoladeTablePath_ov004_0217039a[];
extern char gAccoladeTableFileName_ov004_021703af[];

// USA: LoadEarnedAccolades_ov004_021567f8
// KEEP-NAME
extern "C" ARM int LoadEarnedAccolades_ov004_021567f8(void* menu) {
    char* heap = (char*)func_ov011_021845f8((unsigned char*)menu, 4);
    BackgroundLoader* backgroundLoader = BackgroundLoader::GetInstance();
    SafeAllocator* allocator = (SafeAllocator*)(heap + 4);
    *(void**)((char*)&data_ov004_021707c8 + 12) = allocator->Allocate(0x14);
    int loadTaskId = backgroundLoader->QueueLoadFileInGP2(gAccoladeTablePath_ov004_0217039a, gAccoladeTableFileName_ov004_021703af, 0);
    if (loadTaskId < 0) return 0;
    while (!backgroundLoader->GetTaskStatus(loadTaskId)) {
        backgroundLoader->RemoveAllLocks();
    }
    if (backgroundLoader->GetDetailedTaskStatus(loadTaskId) != 2) {
        backgroundLoader->RemoveTask(loadTaskId);
        return 0;
    }
    void* scriptData;
    unsigned int scriptSize;
    backgroundLoader->GetLoadedFileByID(loadTaskId, &scriptData, &scriptSize);
    if (scriptData != 0) {
        ClearAccoladeTable_020a13c4(*(Struct_020a13c4**)((char*)&data_ov004_021707c8 + 12));
        RunAccoladeTableScript_020a147c(*(void**)((char*)&data_ov004_021707c8 + 12), allocator, (Struct_02013fb4*)scriptData, scriptSize, 0, 0, 0xf);
    }
    backgroundLoader->RemoveTask(loadTaskId);
    if (scriptData == 0) return 0;

    short* accoladeIds = (short*)allocator->Allocate(0x3c0);
    *(short**)((char*)&data_ov004_021707c8 + 8) = accoladeIds;
    memset(accoladeIds, 0, 0x3c0);
    unsigned int earnedBits[15];
    __clear(earnedBits, sizeof(earnedBits));
    GetEarnedAccoladeBits_020ac460(earnedBits);

    int i, accoladeId, earnedCount;
    for (earnedCount = 0, i = 0; i < 0x1e0; i++) {
        accoladeId = i + 1;
        AccoladeTable_020a15bc* table = *(AccoladeTable_020a15bc**)((char*)&data_ov004_021707c8 + 12);
        if (FindAccolade_020a15bc(table, (short)accoladeId)) {
            int wordIndex = accoladeId / 32;
            int bitIndex = accoladeId % 32;
            if (earnedBits[wordIndex] & (1u << bitIndex)) {
                (*(short**)((char*)&data_ov004_021707c8 + 8))[earnedCount] = accoladeId;
                earnedCount++;
            }
        }
    }
    short* sortedAccoladeIds = (short*)allocator->Allocate(0x3c0);
    *(short**)((char*)&data_ov004_021707c8 + 4) = sortedAccoladeIds;
    memset(sortedAccoladeIds, 0, 0x3c0);
    data_ov004_021707c8 = allocator->Allocate(0x1000);
    memset(data_ov004_021707c8, 0, 0x1000);
    return 0;
}
