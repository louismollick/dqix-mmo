#include <globaldefs.h>
#if defined(jpn)
#define IS_JPN 1
#else
#define IS_JPN 0
#endif
#include "Filesystem/BackgroundLoader.h"
#include "Memory/SafeAllocator.h"
#include "std_library_functions.h"

struct Struct_02020fc4;
struct Struct_02020fc4_2;
struct BGImage_02020fc4_3;

extern "C" void func_0203bb1c(struct Struct_02020fc4* arg0);
extern "C" void func_0203bb3c(struct Struct_02020fc4_2* arg0, char* arg1, SafeAllocator* arg2, int arg3, unsigned short arg4);
extern "C" void DrawBGImage_0203bcb8(struct BGImage_02020fc4_3* image, int x, int y);
extern "C" int AppendBGCharacterData_0203b784(int* bgVRAMManager, int isSubScreen, int bgIndex, int characterData, unsigned int size, unsigned int tileCount);
extern "C" void* GetBGVRAMManager_0203b628(void);

struct Struct_02020fc4_4 {
    char unknown_0_[0x14];
    int scrollMode_14_;
    char unknown_18_[0x5c];
    int fillByte_74_;
    unsigned char backgroundWidth_78_;
    unsigned char backgroundHeight_79_;
    char unknown_7a_[0x12];
    unsigned short backgroundCharacterBase_8c_;
};

#if defined(jpn)
typedef int Type_02020fc4;
#else
typedef int* Type_02020fc4;
#endif
// USA: LoadMinimapBackground_02020fc4
extern "C" ARM void LoadMinimapBackground_02020fc4(struct Struct_02020fc4_4* subScreenDisplay, Type_02020fc4 loadTaskId, SafeAllocator* allocator) {
    BackgroundLoader* loader = BackgroundLoader::GetInstance();
    int* bgVRAMManager = (int*)GetBGVRAMManager_0203b628();

    if (subScreenDisplay->scrollMode_14_ == 3) {
        subScreenDisplay->fillByte_74_ = 0;
    } else {
        void* fileData = 0;
        unsigned int length = 0;
        loader->GetLoadedFileByID((IS_JPN ? (int)loadTaskId : *(int*)loadTaskId), &fileData, &length);
        func_0203bb1c((struct Struct_02020fc4*)((char*)subScreenDisplay + 0x78));
        func_0203bb3c((struct Struct_02020fc4_2*)((char*)subScreenDisplay + 0x78), (char*)fileData, allocator, 1, 1);

        int row;
        for (row = 0; row < 0x20 / subScreenDisplay->backgroundHeight_79_; row++) {
            int column;
            for (column = 0; column < 0x20 / subScreenDisplay->backgroundWidth_78_; column++) {
                DrawBGImage_0203bcb8((struct BGImage_02020fc4_3*)((char*)subScreenDisplay + 0x78),
                                    column * subScreenDisplay->backgroundWidth_78_, row * subScreenDisplay->backgroundHeight_79_);
            }
        }

        int blankCharacter[8];
        subScreenDisplay->fillByte_74_ = subScreenDisplay->backgroundWidth_78_ * subScreenDisplay->backgroundHeight_79_ + subScreenDisplay->backgroundCharacterBase_8c_;
        memset(blankCharacter, 0, 0x20);
        AppendBGCharacterData_0203b784(bgVRAMManager, 1, 0, (int)blankCharacter, 0x20, 1);
    }

    BackgroundLoader::GetInstance()->RemoveTask(IS_JPN ? (int)loadTaskId : *(int*)loadTaskId);
#if !defined(jpn)
    *loadTaskId = -1;
#endif
}
