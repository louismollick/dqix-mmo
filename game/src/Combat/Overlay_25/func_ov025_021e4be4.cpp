#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "std_library_functions.h"

extern "C" SafeAllocator* GetCurrentAllocator_ov025_021e8a54(char* bactResources);
struct Struct_ov025_021e27c8;
extern "C" void RemoveBACTLoadTask_ov025_021eb084(struct Struct_ov025_021e27c8* arg0, int taskId);
struct ObjectArchiveLoadInfo_0203d028_11;
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);
extern "C" void SetCamera_020100c4(GameState* gameState, int camera);

struct BoneCamera_0204a120;
extern "C" void InitBoneCamera_0204a120(struct BoneCamera_0204a120* camera);
struct BoneCamera_0204a3f0_2;
struct Struct_0204a3f0;
extern "C" void SetBoneCameraObject_0204a3f0(struct BoneCamera_0204a3f0_2* camera, struct Struct_0204a3f0* trackedObject);
extern "C" void SetBoneCameraEyeBone_0204a440(char* camera, const char* boneName);
extern "C" void SetBoneCameraTargetBone_0204a464(char* camera, const char* boneName);

struct Struct_ov025_021e267c_3 {
    unsigned char unknown_0_;
    unsigned char resourceLevel_1_;
    unsigned short unknown_2_;
    unsigned short unknown_4_;
    struct Struct_ov025_021e267c_3* pNext_8_;
};
struct Struct_ov025_021e267c_2;
extern "C" void AddBACTResourceRecord_ov025_021e8bac(struct Struct_ov025_021e267c_2* bactResources, struct Struct_ov025_021e267c_3* record);

struct Struct_ov025_021ef988_11 {
#if defined(jpn)
    char unknown_0_[4];
#else
    char unknown1_0_[0xc];
#endif

    char* unknown_c_;
};

struct Struct_ov025_021e4be4 {
    char unknown_0_[8];
    char* unknown_8_;
};

extern struct Struct_ov025_021ef988_11 data_ov025_021ef988;
extern char gDataPathPrefix_ov025_021eef78[];
extern const char gCameraEyeBoneName_ov025_021ef7f7[];
extern const char gCameraTargetBoneName_ov025_021ef7fb[];

// USA: func_ov025_021e4be4
extern "C" ARM int func_ov025_021e4be4(struct Struct_ov025_021e4be4* arg0) {
    GameState* var0 = GameState::GetInstance();
    BackgroundLoader* var1 = BackgroundLoader::GetInstance();
    SafeAllocator* var2 = GetCurrentAllocator_ov025_021e8a54(data_ov025_021ef988.unknown_c_);

    char var3[0x28];
    int var4 = 0x28;
    unsigned char* var5 = (unsigned char*)var3;
    unsigned char* var6 = (unsigned char*)gDataPathPrefix_ov025_021eef78;
    do {
        *var5 = *var6;
        var5++;
        var6++;
    } while (--var4);
    strcat(var3, arg0->unknown_8_);

    void* var7;
    unsigned int var8;
    int var9 = var1->GetLoadedFileByName(var3, &var7, &var8);
    if (var7 == NULL) {
        if (var9 >= 0) {
            var1->RemoveTask(var9);
            RemoveBACTLoadTask_ov025_021eb084((struct Struct_ov025_021e27c8*)data_ov025_021ef988.unknown_c_, var9);
        }
        return 1;
    }

    Object3D* var10 = (Object3D*)var2->Allocate(sizeof(Object3D));
    if (var10 == NULL) {
        var1->RemoveTask(var9);
        RemoveBACTLoadTask_ov025_021eb084((struct Struct_ov025_021e27c8*)data_ov025_021ef988.unknown_c_, var9);
        return 1;
    }

    Struct_ov025_021e267c_3* var11 = (Struct_ov025_021e267c_3*)var2->Allocate(sizeof(Struct_ov025_021e267c_3));
    if (var11 == NULL) {
        var1->RemoveTask(var9);
        RemoveBACTLoadTask_ov025_021eb084((struct Struct_ov025_021e27c8*)data_ov025_021ef988.unknown_c_, var9);
        return 1;
    }

    var10->Initialize();
    ObjectArchiveLoadInfo var12;
    ClearObjectArchiveLoadInfo_0203dafc((struct ObjectArchiveLoadInfo_0203d028_11*)&var12);
    var12.fileData = var7;
    var12.unk_8 = var8;
    var12.allocator = var2;
    var12.unk_10 = 1;
    if (!var10->LoadFromCHRArchive(&var12)) {
        var1->RemoveTask(var9);
        RemoveBACTLoadTask_ov025_021eb084((struct Struct_ov025_021e27c8*)data_ov025_021ef988.unknown_c_, var9);
        return 1;
    }
    var1->RemoveTask(var9);
    RemoveBACTLoadTask_ov025_021eb084((struct Struct_ov025_021e27c8*)data_ov025_021ef988.unknown_c_, var9);

    char* var13 = (char*)var2->Allocate(0x268);
    if (var13 == NULL) {
        var1->RemoveTask(var9);
        RemoveBACTLoadTask_ov025_021eb084((struct Struct_ov025_021e27c8*)data_ov025_021ef988.unknown_c_, var9);
        return 1;
    }

    InitBoneCamera_0204a120((struct BoneCamera_0204a120*)var13);
    SetBoneCameraObject_0204a3f0((struct BoneCamera_0204a3f0_2*)var13, (struct Struct_0204a3f0*)var10);
    SetBoneCameraEyeBone_0204a440(var13, gCameraEyeBoneName_ov025_021ef7f7);
    SetBoneCameraTargetBone_0204a464(var13, gCameraTargetBoneName_ov025_021ef7fb);
    SetCamera_020100c4(var0, (int)var13);
    var11->unknown_0_ = 3;
    AddBACTResourceRecord_ov025_021e8bac((struct Struct_ov025_021e267c_2*)data_ov025_021ef988.unknown_c_, var11);
    return 1;
}
