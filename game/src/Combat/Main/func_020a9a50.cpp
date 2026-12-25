#include <globaldefs.h>
#include "std_library_functions.h"
#include "GameState/GameState.h"

extern "C" void SetStoryChapter_02010774(char* gameState, int chapter);
extern "C" void SetStoryStep_020107a8(char* gameState, int step);
extern "C" void SetStorySubStep_020107dc(char* gameState, int subStep);
extern "C" void SetStoryProgress_02010810(char* gameState, int progress);
struct Struct_020a99d0_3;
extern "C" void func_020a99d0(struct Struct_020a99d0_3* arg0, struct Struct_020a99d0_3* arg1);

struct Struct_020a9a50 {
    int storyChapter_0_;
    int storyStep_4_;
    int storySubStep_8_;
    int storyProgress_c_;
    char unknown_10_[0x342 - 0x10];
    unsigned char storyRecordIndex_342_;
};

// USA: LoadStoryData_020a9a50
extern "C" ARM int LoadStoryData_020a9a50(Struct_020a9a50* storyData, char* flagManager, int isPartialRestore) {
    char* gameState = (char*)GameState::GetInstance();
    SetStoryChapter_02010774(gameState, storyData->storyChapter_0_);
    SetStoryStep_020107a8(gameState, storyData->storyStep_4_);
    SetStorySubStep_020107dc(gameState, storyData->storySubStep_8_);
    SetStoryProgress_02010810(gameState, storyData->storyProgress_c_);
    if (isPartialRestore != 0) {
        memcpy(flagManager, (char*)storyData + 0x10, 0x8c);
        memcpy(flagManager + 0x8c, (char*)storyData + 0x9c, 0x15f);
        memcpy(flagManager + 0x2c0, (char*)storyData + 0x2d0, 0xc);
        memcpy(flagManager + 0x2cc, (char*)storyData + 0x2dc, 0x66);
        *(unsigned char*)(flagManager + 0x332) = storyData->storyRecordIndex_342_;
    } else {
        func_020a99d0((struct Struct_020a99d0_3*)flagManager, (struct Struct_020a99d0_3*)((char*)storyData + 0x10));
    }
    return 1;
}
