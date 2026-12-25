#include <globaldefs.h>

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif
class AllocatorUnion;
extern "C" void func_02012da4(AllocatorUnion*, void*);

extern int gMainHeap_02114e20;

struct Struct_0209cbb8 {
    int* pEntries_0_;
    unsigned char count_4_;
    unsigned char capacity_5_;
};
extern "C" void ResetZoneMusicOverrides_0209cbb8(struct Struct_0209cbb8*);

// USA: FreeZoneMusicOverrides_0209cd24
extern "C" ARM void FreeZoneMusicOverrides_0209cd24(struct Struct_0209cbb8* overrides) {
    if (overrides->pEntries_0_ != NULL) {
        func_02012da4((AllocatorUnion*)(&gMainHeap_02114e20), (void*)(overrides->pEntries_0_));
    }
    ResetZoneMusicOverrides_0209cbb8(overrides);
}
