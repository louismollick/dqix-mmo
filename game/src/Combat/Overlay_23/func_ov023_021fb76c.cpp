#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);

struct Struct_020534ac_2;

struct Struct_020534ac;

extern "C" {
    int GetMenuLoadTaskId_ov023_021f6bb8(void* objectList);
    void SetMenuLoadTaskId_ov023_021f6bb0(void* objectList, int taskId);
    void LoadMenuObjectOBJSPRSprite_ov023_021fb9c4(void* object, void* menu, int fileData, int fileSize);
}

struct Struct_ov023_021fb76c {
    char unknown_0_[0x1c];
    int unknown_1c_;
};

// USA: func_ov023_021fb76c
extern "C" ARM int func_ov023_021fb76c(struct Struct_ov023_021fb76c* arg0, void* arg1) {
    void* var0 = GetMenuObjectList_ov011_021849c8(arg1);
    int var1 = (int)BackgroundLoader::GetInstance();
    int var2 = GetMenuLoadTaskId_ov023_021f6bb8(var0);
    if (((BackgroundLoader*)(var1))->GetTaskStatus((int)(var2))) {
        if (((BackgroundLoader*)((struct Struct_020534ac_2*)var1))->GetDetailedTaskStatus((int)(var2)) == 2) {
            int var3, var4;
            ((BackgroundLoader*)((struct Struct_020534ac*)var1))->GetLoadedFileByID((int)(var2), (void**)(&var3), (unsigned int*)(&var4));
            LoadMenuObjectOBJSPRSprite_ov023_021fb9c4(arg0, arg1, var3, var4);
        }

        ((BackgroundLoader*)(var1))->RemoveTask((int)(var2));
        SetMenuLoadTaskId_ov023_021f6bb0(var0, -1);
        return 2;
    }
    return arg0->unknown_1c_;
}
