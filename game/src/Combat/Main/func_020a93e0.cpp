#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "NitroSDK/Memory/AllocatorUnion.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct Struct_0201099c_6 {
    int unknown_0_;
    short count_4_;
    short capacity_6_;
    short version_8_;
    char unknown_a_[2];
    int unknown_c_;
    short maleNameCount_10_;
    char unknown_12_[2];
    int unknown_14_;
    short femaleNameCount_18_;
};
extern "C" void ClearPresetTable_02089db4(struct Struct_0201099c_6* table);
extern "C" void ResetPresetTable_02089ddc(struct Struct_0201099c_6* table);
extern "C" void LoadPresetTable_02089de8(void* table, void* allocator, const char* path);

struct Struct_02089fb0 {
    signed char id_0_;
    unsigned char unknown_1_[0x3f];
};
struct Struct_02086f24_5 {
    struct Struct_02089fb0* pEntries_0_;
    short count_4_;
};
extern "C" struct Struct_02089fb0* FindPresetEntry_02089fb0(struct Struct_02086f24_5* table, int id);

extern "C" int func_020426bc(char* arg0, unsigned char* arg1, int arg2);

extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion* allocator, unsigned int size);
extern "C" void func_02012da4(AllocatorUnion* arg0, void* arg1);
extern AllocatorUnion gMainHeap_02114e20;

struct Struct_020a93e0 {
    unsigned char unknown_0_[0x13f];
    unsigned char unknown_13f_0_ : 3;
};

// USA: func_020a93e0
extern "C" ARM void func_020a93e0(char* arg0) {
    char* var0;
    int var1;
    int var2;
    for (var2 = 0; var2 < 13; var2++) {
        char* var3 = arg0 + var2 * 0x23c;
        if (((struct Struct_020a93e0*)var3)->unknown_13f_0_ != 0) {
            struct Struct_0201099c_6 var4;
            SafeAllocator var5;
            var5.ResetAllocatorPointer();
            void* var6 = AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x800);
            var5.CreateTypeA(var6, 0x800);
            ClearPresetTable_02089db4(&var4);
            LoadPresetTable_02089de8(&var4, &var5, 0);
            var1 = *(unsigned char*)(arg0 + 0x1d11) + *(unsigned char*)(arg0 + 0x1d0c);
            for (; var2 < var1; var2++) {
                var0 = arg0 + var2 * 0x23c;
                int var7 = ((struct Struct_020a93e0*)var0)->unknown_13f_0_;
                if (var7 != 0) {
                    struct Struct_02089fb0* var8 = FindPresetEntry_02089fb0(
                        (struct Struct_02086f24_5*)&var4, (short)(var7 + 7));
                    char* var9 = *(char**)((char*)var8 + 4);
                    func_020426bc(var9, (unsigned char*)(var0 + 0x140), 1);
                }
            }
            SignedAllocatorHeader* var10 = var5.GetSignedAllocator();
            ResetPresetTable_02089ddc(&var4);
            var5.Destroy();
            func_02012da4(&gMainHeap_02114e20, var10);
            return;
        }
    }
}
