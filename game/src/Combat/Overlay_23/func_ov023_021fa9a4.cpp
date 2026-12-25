#include <globaldefs.h>

#include "Filesystem/BackgroundLoader.h"

extern "C" void* GetMenuObjectList_ov011_021849c8(void* menu);

extern "C" {
    int GetMenuLoadTaskId_ov023_021f6bb8(void* objectList);
    void SetMenuLoadTaskId_ov023_021f6bb0(void* objectList, int taskId);
    void LoadMenuObjectSpriteSet_ov023_021fab48(void* object, void* menu, const void* archive, int archiveSize);
}

struct Struct_ov023_021fa9a4 {
    char unknown_0_[0x1c];
    int unknown_1c_;
};

// USA: func_ov023_021fa9a4
extern "C" ARM int func_ov023_021fa9a4(struct Struct_ov023_021fa9a4* arg0, void* arg1) {
    void* var0 = GetMenuObjectList_ov011_021849c8(arg1);
    BackgroundLoader* var1 = BackgroundLoader::GetInstance();
    int var2 = GetMenuLoadTaskId_ov023_021f6bb8(var0);
    if (var1->GetTaskStatus(var2)) {
        if (var1->GetDetailedTaskStatus(var2) == BackgroundLoader::TaskStatus_Complete) {
            void* var3;
            unsigned int var4;
            var1->GetLoadedFileByID(var2, &var3, &var4);
            LoadMenuObjectSpriteSet_ov023_021fab48(arg0, arg1, var3, var4);
        }

        var1->RemoveTask(var2);
        SetMenuLoadTaskId_ov023_021f6bb0(var0, -1);
        return 2;
    }
    return arg0->unknown_1c_;
}
