#include <globaldefs.h>
#include "Input/Input.h"

#if defined(jpn)
#define func_02012da4 func_02012b6c
#endif

struct Struct_ov015_0218eef0 {};
struct Struct_ov015_0218f02c : Struct_ov015_0218eef0 {};
struct Struct_ov015_02191c70 { Struct_ov015_0218f02c* unknown_0_; Struct_ov015_02191c70* unknown_4_; };
struct Struct_ov015_02191c70_2 {
    int unknown_0_;
    unsigned short unknown_4_;
    unsigned char unknown_6_;
    unsigned char unknown_7_;
    Struct_ov015_02191c70_2* unknown_8_;
};
struct Struct_ov015_0218bb14 { int pName_0_; Struct_ov015_02191c70_2* unknown_4_; };
struct Struct_ov015_0218bb14_2 { void* unknown_0_; Struct_ov015_0218bb14* unknown_4_; void* unknown_8_; int presetCount_c_; };
struct Struct_ov015_02191c70_3 {
    char unknown_0_[0x2c];
    Struct_ov015_02191c70* pFirstModelNode_2c_;
    char unknown_30_[0xc];
    Struct_ov015_0218bb14_2 menuTables_3c_;
    char unknown_4c_[0x1a4-0x4c];
    int unknown_1a4_;
};
struct Struct_ov015_02191c70_4 {
    int unknown_0_;
    int unknown_4_;
    unsigned short unknown_8_;
    unsigned char unknown_a_;
    unsigned char unknown_b_;
};
struct AllocatorUnion;
extern AllocatorUnion gMainHeap_02114e20;
extern "C" Struct_ov015_0218bb14* func_ov015_0218bb14(Struct_ov015_0218bb14_2*, int);
extern "C" void* AllocateRoundedSize_02012d88(AllocatorUnion*, unsigned int);
extern "C" void func_02012da4(AllocatorUnion*, void*);
extern "C" void InitViewerModel_ov015_0218eef0(Struct_ov015_0218eef0*);
extern "C" int func_ov015_0218f02c(Struct_ov015_0218f02c*, int, int);
extern "C" void FreeViewerModelBuffers_ov015_0218f0c4(Struct_ov015_0218f02c*);
extern "C" void LoadViewerModelMotion_ov015_0218f308(Struct_ov015_0218f02c*, int);
extern "C" int func_ov015_0218f27c(Struct_ov015_0218f02c*, Struct_ov015_02191c70_4*);

// USA: func_ov015_02191c70
extern "C" ARM void func_ov015_02191c70(Struct_ov015_02191c70_3* arg0, int arg1) {
    Struct_ov015_0218bb14* var0 = func_ov015_0218bb14(&arg0->menuTables_3c_, arg1);
    if (!var0) return;
    if (g_keyManager.TestKeysHeld(0x100)) {
        Struct_ov015_02191c70* var1 = arg0->pFirstModelNode_2c_;
        while (var1) {
            FreeViewerModelBuffers_ov015_0218f0c4(var1->unknown_0_);
            func_02012da4(&gMainHeap_02114e20, var1->unknown_0_);
            Struct_ov015_02191c70* var2 = var1;
            var1 = var1->unknown_4_;
            func_02012da4(&gMainHeap_02114e20, var2);
        }
        arg0->pFirstModelNode_2c_ = 0;
    }
    Struct_ov015_02191c70_2* var3 = var0->unknown_4_;
    int var4;
    Struct_ov015_02191c70* var5;
    Struct_ov015_0218f02c* var6 = 0;
    for (; var3; var3 = var3->unknown_8_) {
        var4 = arg0->unknown_1a4_;
        if (var3->unknown_6_ == 8 || var3->unknown_6_ == 9 || var3->unknown_6_ == 10) {
            switch (var3->unknown_6_) {
            case 8: arg0->unknown_1a4_ = 0x1e; break;
            case 9: arg0->unknown_1a4_ = 0x1f; break;
            case 10: arg0->unknown_1a4_ = 0x20; break;
            }
            if (var6) LoadViewerModelMotion_ov015_0218f308(var6, var3->unknown_0_);
            arg0->unknown_1a4_ = var4;
        } else if (var3->unknown_6_ == 11) {
            if (var6) LoadViewerModelMotion_ov015_0218f308(var6, var3->unknown_0_);
        } else {
            var5 = (Struct_ov015_02191c70*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 8);
            if (!var5) return;
            var5->unknown_0_ = 0;
            var5->unknown_4_ = 0;
            var6 = var5->unknown_0_ = (Struct_ov015_0218f02c*)AllocateRoundedSize_02012d88(&gMainHeap_02114e20, 0x5c);
            if (!var6) {
                func_02012da4(&gMainHeap_02114e20, var5);
                return;
            }
            InitViewerModel_ov015_0218eef0(var6);
            if (!func_ov015_0218f02c(var6, (int)arg0, var3->unknown_6_)) {
                func_02012da4(&gMainHeap_02114e20, var5->unknown_0_);
                var5->unknown_0_ = 0;
                func_02012da4(&gMainHeap_02114e20, var5);
                return;
            }
            Struct_ov015_02191c70_4 var7;
            var7.unknown_0_ = 0;
            var7.unknown_4_ = 0;
            var7.unknown_8_ = 0;
            var7.unknown_a_ = 0;
            var7.unknown_b_ = 0;
            var7.unknown_0_ = var3->unknown_0_;
            var7.unknown_4_ = var3->unknown_0_;
            var7.unknown_8_ = var3->unknown_4_;
            if (!func_ov015_0218f27c(var6, &var7)) {
                FreeViewerModelBuffers_ov015_0218f0c4(var5->unknown_0_);
                func_02012da4(&gMainHeap_02114e20, var5->unknown_0_);
                var5->unknown_0_ = 0;
                func_02012da4(&gMainHeap_02114e20, var5);
                return;
            }
            Struct_ov015_02191c70** var8 = &arg0->pFirstModelNode_2c_;
            while (*var8) var8 = &(*var8)->unknown_4_;
            *var8 = var5;
        }
    }
}
