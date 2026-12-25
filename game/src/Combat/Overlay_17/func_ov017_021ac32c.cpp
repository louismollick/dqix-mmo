#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"
#include "GameState/GameState.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

extern "C" void CancelFontLoad_02094ab0(void);
extern "C" int GetMessageWindow_020421a0(void);
extern "C" void ResetMessageWindow_02043204(char* window);
extern "C" void CloseMessageWindow_02043124(void* window);
extern "C" int GetFontLoader_02094a00(void);
extern "C" void EnablePlayerControl_020397c0(void* object);
extern "C" int GetFollowCamera_020100f8(char* gameState);
extern "C" void ClearCameraFlags_020a28b0(unsigned char* camera, int flags);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern "C" void LoadFileTables_020a0c0c(void);

extern int gMainHeap_02114e20;

struct Struct_ov017_021ac32c {
    char unknown_0_[0xc];
    int entry_c_;
    SafeAllocator allocator_10_;
};

// USA: EndBookshelfTask_ov017_021ac32c
extern "C" ARM void EndBookshelfTask_ov017_021ac32c(struct Struct_ov017_021ac32c* task) {
    void* messageWindow = (void*)GetMessageWindow_020421a0();
    ResetMessageWindow_02043204((char*)messageWindow);
    CloseMessageWindow_02043124(messageWindow);
    GetFontLoader_02094a00();
    CancelFontLoad_02094ab0();
    GameState* gameState = GameState::GetInstance();
    EnablePlayerControl_020397c0(gameState->GetUnknownGameObject());

    void* allocatorHeader = task->allocator_10_.GetSignedAllocator();
    if (allocatorHeader != NULL) {
        task->allocator_10_.Destroy();
        func_02012da4((AllocatorUnion*)&gMainHeap_02114e20, allocatorHeader);
        LoadFileTables_020a0c0c();
    }
    task->entry_c_ = 0;
    int camera = GetFollowCamera_020100f8((char*)gameState);
    if (camera == 0) return;
    ClearCameraFlags_020a28b0((unsigned char*)camera, 3);
}
