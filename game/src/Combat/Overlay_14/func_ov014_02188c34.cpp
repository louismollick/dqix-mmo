#include <globaldefs.h>
#if defined(jpn)
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif

#include "Filesystem/BackgroundLoader.h"

struct Struct_ov014_021845ec;
extern "C" int ResetMonsterHauntsLoad_ov014_02188d10(struct Struct_ov014_021845ec* monsterHaunts);
extern "C" void func_ov014_02188d48(void* arg0, int arg1, void* arg2, unsigned int arg3, short arg4);
extern "C" int UpdateMonsterHauntsLoad_ov014_02188c34(void* monsterHaunts);

extern int data_ov014_021897c4;

// USA: UpdateMonsterHauntsLoad_ov014_02188c34
extern "C" ARM int UpdateMonsterHauntsLoad_ov014_02188c34(void* monsterHaunts) {
    char* monsterHauntsBytes = (char*)monsterHaunts;
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    short step = *(short*)(monsterHauntsBytes + 0x16);
    switch (step) {
    case 1:
#if defined(jpn)
        *(int*)(monsterHauntsBytes + 0x18) = ((BackgroundLoader*)(backgroundLoader))->QueueLoadFile((const char*)(*(int*)&data_ov014_021897c4), (SafeAllocator*)(0));
#else
        *(int*)(monsterHauntsBytes + 0x18) = ((BackgroundLoader*)(backgroundLoader))->QueueLoadFileInGP2((const char*)(*(int*)((char*)&data_ov014_021897c4 + 4)), (const char*)(*(int*)&data_ov014_021897c4), (SafeAllocator*)(0));
#endif
        *(short*)(monsterHauntsBytes + 0x16) = 2;
        return UpdateMonsterHauntsLoad_ov014_02188c34(monsterHauntsBytes);
    case 2:
        if (((BackgroundLoader*)(backgroundLoader))->GetTaskStatus((int)(*(int*)(monsterHauntsBytes + 0x18))) == 0) return 0;
        *(short*)(monsterHauntsBytes + 0x16) = 3;
        return UpdateMonsterHauntsLoad_ov014_02188c34(monsterHauntsBytes);
    case 3: {
        int fileData = 0, fileSize = 0;
        ((BackgroundLoader*)(backgroundLoader))->GetLoadedFileByID((int)(*(int*)(monsterHauntsBytes + 0x18)), (void**)(&fileData), (unsigned int*)(&fileSize));
        func_ov014_02188d48(monsterHauntsBytes, *(int*)(monsterHauntsBytes + 0x1c), (void*)fileData, (unsigned int)fileSize, *(short*)(monsterHauntsBytes + 0x14));
        ResetMonsterHauntsLoad_ov014_02188d10((struct Struct_ov014_021845ec*)monsterHauntsBytes);
        return 1;
    }
    default:
        return 1;
    }
}
