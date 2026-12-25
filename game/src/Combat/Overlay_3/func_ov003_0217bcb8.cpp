#include <globaldefs.h>
#include "Memory/SafeAllocator.h"
#include "World/Object3D.h"
#include "Graphics/BGLayer.h"

struct BGLayer_02020cb8;

struct Struct_ov003_02173c40 {
    int pParentAllocator_0_;
    class SafeAllocator modelAllocator_4_;
    class SafeAllocator subBGAllocator_18_;
    class SafeAllocator mainBGAllocator_2c_;
    unsigned char unknown_40_[0x20];
    unsigned char unknown_60_[0x20];
    unsigned char unknown_80_[0xac];
    unsigned char unknown_12c_;
    signed char legacyBossID_12d_;
    int modelLoadTaskId_130_;
    int enemyAppearanceBGLoadTaskId_134_;
    int scriptBGLoadTaskId_138_;
    int enemyAppearanceScriptLoadTaskId_13c_;
    unsigned char unknown_140_;
    unsigned char unknown_141_;
    unsigned char unknown_142_;
    unsigned char unknown_143_;
    unsigned char unknown_144_[0x160 - 0x144];
    int unknown_160_;
};

// USA: func_ov003_0217bcb8
extern "C" ARM void func_ov003_0217bcb8(Struct_ov003_02173c40* arg0) {
    arg0->pParentAllocator_0_ = 0;
    arg0->modelAllocator_4_.ResetAllocatorPointer();
    arg0->subBGAllocator_18_.ResetAllocatorPointer();
    arg0->mainBGAllocator_2c_.ResetAllocatorPointer();
    ((BGLayer*)((BGLayer_02020cb8*)arg0->unknown_40_))->Reset();
    ((BGLayer*)((BGLayer_02020cb8*)arg0->unknown_60_))->Reset();
    ((Object3D*)arg0->unknown_80_)->Initialize();
    arg0->unknown_12c_ = 0;
    int var0 = arg0->unknown_12c_ - 1;
    arg0->legacyBossID_12d_ = var0;
    arg0->modelLoadTaskId_130_ = var0;
    arg0->enemyAppearanceBGLoadTaskId_134_ = var0;
    arg0->scriptBGLoadTaskId_138_ = var0;
    arg0->enemyAppearanceScriptLoadTaskId_13c_ = var0;
    arg0->unknown_140_ = 0;
    arg0->unknown_141_ = 0;
    arg0->unknown_143_ = 0;
    arg0->unknown_142_ = 0;
    arg0->unknown_160_ = 0;
    *(short*)((char*)arg0 + 0x15c) = 0;
}
