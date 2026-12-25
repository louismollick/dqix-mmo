#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"

extern "C" void* GetMenuObjectList_ov011_021849c8(int menu);
extern "C" int GetMenuLoadTaskId_ov023_021f6bb8(void* objectList);
extern "C" void SetMenuLoadTaskId_ov023_021f6bb0(void* objectList, int taskId);
extern char gDataPathFormat_ov023_021fec3c;

// USA: func_ov023_021fa8fc
extern "C" ARM int func_ov023_021fa8fc(void* arg0, int arg1) {
    void* var4 = GetMenuObjectList_ov011_021849c8(arg1);
    int var5 = GetMenuLoadTaskId_ov023_021f6bb8(var4);
    if (var5 < 0) {
        int var6 = (int)BackgroundLoader::GetInstance();
        char var7[0x50];
        if (*(int*)((char*)arg0 + 0x20) != 0) {
            sprintf(var7, &gDataPathFormat_ov023_021fec3c, *(int*)((char*)arg0 + 0x20));
        } else {
            sprintf(var7, &gDataPathFormat_ov023_021fec3c, *(int*)((char*)arg0 + 0x10));
        }
        int var8;
        if (*(int*)((char*)arg0 + 0x20) != 0) {
            var8 = ((BackgroundLoader*)(var6))->QueueLoadFileInGP2((const char*)((int)var7), (const char*)(*(int*)((char*)arg0 + 0x10)), (SafeAllocator*)(0));
        } else {
            var8 = ((BackgroundLoader*)(var6))->QueueLoadFile((const char*)((int)var7), (SafeAllocator*)(0));
        }
        SetMenuLoadTaskId_ov023_021f6bb0(var4, var8);
        return 1;
    }
    return *(int*)((char*)arg0 + 0x1c);
}
