#include <globaldefs.h>
#include "Memory/SafeAllocator.h"

#if defined(jpn)
enum { Enum_ov005_02159c24_3684 = 0xe60, Enum_ov005_02159c24_4 = 3 };
#else
enum { Enum_ov005_02159c24_3684 = 0xe64, Enum_ov005_02159c24_4 = 4 };
#endif

struct YesNoWindow_020e2490;
extern "C" void InitYesNoWindow_020e2490(YesNoWindow_020e2490*, int, int, void*, SafeAllocator*, int, unsigned char);

struct Struct_ov005_02159c24 {
    char unknown_0_[0x280];
    SafeAllocator allocator_280_;
    char unknown_294_[Enum_ov005_02159c24_3684 - 0x294];
    YesNoWindow_020e2490* pYesNoWindow_e64_;
    void* pSpriteSet_e68_;
};

// USA: InitEquipMenuYesNoWindow_ov005_02159c24
extern "C" ARM void InitEquipMenuYesNoWindow_ov005_02159c24(Struct_ov005_02159c24* equipMenuUI, void* spriteList, void* spriteSet) {
    equipMenuUI->allocator_280_.Reset();
    equipMenuUI->pYesNoWindow_e64_ = (YesNoWindow_020e2490*)equipMenuUI->allocator_280_.Allocate(0x24);
    InitYesNoWindow_020e2490(equipMenuUI->pYesNoWindow_e64_, 0, 1, (void*)spriteList, &equipMenuUI->allocator_280_, Enum_ov005_02159c24_4, 0x40);
    equipMenuUI->pSpriteSet_e68_ = (void*)spriteSet;
}
