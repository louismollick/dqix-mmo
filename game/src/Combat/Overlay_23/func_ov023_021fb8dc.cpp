#include <globaldefs.h>
#include "Filesystem/BackgroundLoader.h"
#include "Filesystem/FileIO.h"
#include "Resource/PAC.h"

extern "C" int GetMenuArchiveLoadTaskId_ov011_021849d8(void* menu);

struct Struct_020534ac_2;

struct Struct_020534ac;


extern "C" void LoadMenuObjectOBJSPRSprite_ov023_021fb9c4(void* object, void* menu, int fileData, int fileSize);

struct Struct_ov023_021fb534 {
    char unknown_0_[0x10];
    char* unknown_10_;
    char unknown_14_[0x1c - 0x14];
    int unknown_1c_;
};

// USA: func_ov023_021fb8dc
extern "C" ARM void func_ov023_021fb8dc(struct Struct_ov023_021fb534* arg0, void* arg1) {
    void* var0 = (void*)(int)BackgroundLoader::GetInstance();
    int var1 = GetMenuArchiveLoadTaskId_ov011_021849d8(arg1);
    if (var1 < 0) {
        return;
    }
    if (!((BackgroundLoader*)(var0))->GetTaskStatus((int)(var1))) {
        return;
    }
    if (((BackgroundLoader*)((struct Struct_020534ac_2*)var0))->GetDetailedTaskStatus((int)(var1)) != 2) {
        return;
    }

    int var2, var3;
    ((BackgroundLoader*)((struct Struct_020534ac*)var0))->GetLoadedFileByID((int)(var1), (void**)(&var2), (unsigned int*)(&var3));

    void* var4;
    unsigned int var5;
    if (GetFileInNarc((void*)var2, arg0->unknown_10_, (const void**)&var4, &var5, 0)) {
        LoadMenuObjectOBJSPRSprite_ov023_021fb9c4(arg0, arg1, var2, var3);
        arg0->unknown_1c_ = 2;
        return;
    }

    var4 = GetFileInPAC((void*)((void*)var2), (const char*)(arg0->unknown_10_), (unsigned int*)(&var5));
    if (var4 == NULL) {
        return;
    }

    LoadMenuObjectOBJSPRSprite_ov023_021fb9c4(arg0, arg1, var2, var3);
    arg0->unknown_1c_ = 2;
}
