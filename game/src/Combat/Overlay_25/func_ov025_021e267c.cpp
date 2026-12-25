#if defined(jpn)
enum { Enum_ov025_021e267c_12 = 0x4 };
#else
enum { Enum_ov025_021e267c_12 = 0xc };
#endif

#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"
#include "World/Object3D.h"

extern "C" void* GetCurrentAllocator_ov025_021e8a54(char* bactResources);
extern "C" unsigned char func_ov025_021e8ba4(void* arg0);
struct ObjectArchiveLoadInfo;

struct Struct_ov025_021e267c;
struct Struct_0208f410;

struct ObjectArchiveLoadInfo_0203d028_11 {
    int unknown_0_;
    int unknown_4_;
    int unknown_8_;
    int unknown_c_;
    int unknown_10_;
    int unknown_14_;
    int unknown_18_;
    int unknown_1c_;
};
extern "C" void ClearObjectArchiveLoadInfo_0203dafc(struct ObjectArchiveLoadInfo_0203d028_11* loadInfo);

struct Struct_ov025_021e267c_2;
struct Struct_ov025_021e267c_3 {
    unsigned char unknown_0_;
    unsigned char resourceLevel_1_;
    unsigned short unknown_2_;
    unsigned short unknown_4_;
    struct Struct_ov025_021e267c_3* pNext_8_;
};
extern "C" void AddBACTResourceRecord_ov025_021e8bac(struct Struct_ov025_021e267c_2* bactResources, struct Struct_ov025_021e267c_3* record);

extern int data_ov025_021ef988;

// USA: ApplyGameObjectCharaFile_ov025_021e267c
extern "C" ARM void ApplyGameObjectCharaFile_ov025_021e267c(int objectIndex, int fileData, int fileSize, int animCallback) {
    GameState* gameState = GameState::GetInstance();
    void* bactResources = *(void**)((char*)&data_ov025_021ef988 + Enum_ov025_021e267c_12);
    void* allocator = GetCurrentAllocator_ov025_021e8a54((char*)bactResources);
    GameObject* object = gameState->GetGameObjectByIndex(objectIndex);
    if (!object) return;
    struct Struct_ov025_021e267c_3* record = (struct Struct_ov025_021e267c_3*)((SafeAllocator*)allocator)->Allocate(0xc);
    if (!record) return;
    char* currentAnimationName = *(char**)((char*)object + 0x14);
    char animationName[0x20];
    if (currentAnimationName) {
        strcpy(animationName, currentAnimationName);
    }
    void* animationTime = (void*)((Object3D*)((struct Struct_ov025_021e267c*)object))->GetCurrentAnimationTime();
    struct ObjectArchiveLoadInfo_0203d028_11 loadInfo;
    ClearObjectArchiveLoadInfo_0203dafc(&loadInfo);
    void* levelResources = *(void**)((char*)&data_ov025_021ef988 + Enum_ov025_021e267c_12);
    loadInfo.unknown_c_ = (int)allocator;
    loadInfo.unknown_4_ = fileData;
    loadInfo.unknown_8_ = fileSize;
    loadInfo.unknown_10_ = 1;
    unsigned char level = func_ov025_021e8ba4(levelResources);
    loadInfo.unknown_1c_ = level + 4;
    object->obj3D_.LoadFromCCHROrCMOTArchive((ObjectArchiveLoadInfo*)&loadInfo, (int (*)(BCFG::AnimationRecord*))animCallback);
    if (currentAnimationName) {
        object->obj3D_.MaybeSetRegularAnimation((char const*)animationName, 0);
        ((Object3D*)((struct Struct_0208f410*)object))->SetCurrentAnimationTime((unsigned int)animationTime);
    }
    record->unknown_0_ = 0;
    record->unknown_2_ = objectIndex;
    record->unknown_4_ = loadInfo.unknown_1c_;
    void* recordResources = *(void**)((char*)&data_ov025_021ef988 + Enum_ov025_021e267c_12);
    AddBACTResourceRecord_ov025_021e8bac((struct Struct_ov025_021e267c_2*)recordResources, record);
}
