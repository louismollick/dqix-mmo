#include <globaldefs.h>
#include "std_library_functions.h"
#include "Memory/SafeAllocator.h"

struct Struct_020277f4 {
    int id_0_;
    char* pName_4_;
    char unknown_8_[0x1c];
};

struct Struct_020277f4_2 {
    char unknown_0_[0x20];
    Struct_020277f4* pImages_20_;
    int imageCount_24_;
    int imageCapacity_28_;
};

// USA: AddMinimapImage_020277f4
extern "C" ARM void AddMinimapImage_020277f4(Struct_020277f4_2* subScreenDisplay, int id, const char* name, void* allocator) {
    if (subScreenDisplay->imageCapacity_28_ <= subScreenDisplay->imageCount_24_) return;
    subScreenDisplay->pImages_20_[subScreenDisplay->imageCount_24_].id_0_ = id;
    char* nameCopy = (char*)((SafeAllocator*)allocator)->Allocate(strlen(name) + 1);
    subScreenDisplay->pImages_20_[subScreenDisplay->imageCount_24_].pName_4_ = nameCopy;
    strcpy(subScreenDisplay->pImages_20_[subScreenDisplay->imageCount_24_].pName_4_, name);
    subScreenDisplay->imageCount_24_ = subScreenDisplay->imageCount_24_ + 1;
}
