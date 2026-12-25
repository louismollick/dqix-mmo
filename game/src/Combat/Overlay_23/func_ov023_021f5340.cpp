#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"


struct Struct_020534ac;

extern "C" void func_ov023_021f5448(void* arg0, int arg1, int arg2, int arg3);
extern "C" int ResetExperienceAdjustTableLoad_ov023_021f5410(void* experienceAdjustTable);
extern "C" int UpdateExperienceAdjustTableLoad_ov023_021f5340(void* experienceAdjustTable);

extern int gExperienceShareTablePath_ov023_021fe334;

// USA: UpdateExperienceAdjustTableLoad_ov023_021f5340
extern "C" ARM int UpdateExperienceAdjustTableLoad_ov023_021f5340(void* experienceAdjustTable) {
    char* experienceAdjustTableBytes = (char*)experienceAdjustTable;
    int backgroundLoader = (int)BackgroundLoader::GetInstance();
    short loadState = *(short*)(experienceAdjustTableBytes + 0xc);
    switch (loadState) {
    case 1:
        *(int*)(experienceAdjustTableBytes + 0x10) = ((BackgroundLoader*)(backgroundLoader))->QueueLoadFile((const char*)(gExperienceShareTablePath_ov023_021fe334), (SafeAllocator*)(0));
        *(short*)(experienceAdjustTableBytes + 0xc) = 2;
        return UpdateExperienceAdjustTableLoad_ov023_021f5340(experienceAdjustTableBytes);
    case 2:
        if (((BackgroundLoader*)(backgroundLoader))->GetTaskStatus((int)(*(int*)(experienceAdjustTableBytes + 0x10))) == 0) return 0;
        *(short*)(experienceAdjustTableBytes + 0xc) = 3;
        return UpdateExperienceAdjustTableLoad_ov023_021f5340(experienceAdjustTableBytes);
    case 3: {
        int fileData = 0, fileSize = 0;
        ((BackgroundLoader*)((struct Struct_020534ac*)backgroundLoader))->GetLoadedFileByID((int)(*(int*)(experienceAdjustTableBytes + 0x10)), (void**)(&fileData), (unsigned int*)(&fileSize));
        func_ov023_021f5448(experienceAdjustTableBytes, *(int*)(experienceAdjustTableBytes + 0x14), fileData, fileSize);
        ResetExperienceAdjustTableLoad_ov023_021f5410(experienceAdjustTableBytes);
        return 1;
    }
    default:
        return 1;
    }
}
