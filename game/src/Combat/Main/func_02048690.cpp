#include <globaldefs.h>
#include "World/Object3D.h"

extern "C" void UpdateCombatant_020489e8(void* combatant);
struct Struct_02010604;
extern "C" void SetMotion_02033b88(Struct_02010604*, int);
extern "C" void* GetEffectManager_02057924(void);
extern "C" void PlayEffect_02057fb4(void*, int, void*);

struct SoundEffectManager_02108760;
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern unsigned char gSoundEffectManager_02108760;

struct Struct_02048690 {
    unsigned char animName_0_;
    unsigned char unknown_1_[0xf];
    unsigned char animationFlags_10_;
    unsigned char unknown_11_0_ : 1;
    unsigned char unknown_11_1_ : 1;
    unsigned char isClipped_11_2_ : 1;
    unsigned char unknown_11_3_ : 1;
    unsigned char unknown_11_4_ : 1;
    unsigned char unknown_11_5_ : 1;
    unsigned char unknown_11_6_ : 1;
    unsigned char unknown_11_7_ : 1;
    short startDelay_12_;
    short parentObjectIndex_14_;
    short parentBoneIndex_16_;
    short lifetime_18_;
    short soundEffectIndex_1a_;
    short soundEffectTime_1c_;
    short unknown_1e_;
    int velocityX_20_; int velocityY_24_; int velocityZ_28_; int positionX_2c_; int positionY_30_;
    int positionZ_34_; int rotationX_38_; int rotationY_3c_; int rotationZ_40_;
    int scaleX_44_; int scaleY_48_; int scaleZ_4c_;
};

struct Struct_02048690_2 {
    char unknown_0_[0xe0];
    unsigned char unknown_e0_0_ : 3;
    unsigned char unknown_e0_3_ : 1;
    char unknown_e1_[0x183 - 0xe1];
    unsigned char unknown_183_;
    char unknown_184_[0x18e - 0x184];
};

// USA: func_02048690
extern "C" ARM void func_02048690(void* arg0) {
    struct Struct_02048690_2* var0 = (struct Struct_02048690_2*)arg0;

    UpdateCombatant_020489e8(var0);

    if (var0->unknown_183_ != 0) {
        var0->unknown_183_--;
        if (var0->unknown_183_ == 0) {
            SetMotion_02033b88((Struct_02010604*)var0, 5);
        }
    }

    if (var0->unknown_e0_3_ == 0) return;

    void* var1 = GetEffectManager_02057924();
    ((Object3D*)var0)->TransitionInheritedAlpha(0, 0x1f4);

    int var2 = *(short*)((char*)var0 + 0x100 + 0x8e) - 0x1000;
    int var3 = (int)(((long long)var2 * 0x800 + 0x800) >> 12);
    var3 = var3 + 0x1000;
    var3 = (int)(((long long)var3 * 0x10a + 0x800) >> 12);

    struct Struct_02048690 var4;
    var4.animName_0_ = 0;
    var4.animationFlags_10_ = 1;
    var4.startDelay_12_ = 0;
    var4.parentObjectIndex_14_ = -1;
    var4.parentBoneIndex_16_ = -1;
    var4.lifetime_18_ = -1;
    var4.soundEffectIndex_1a_ = -1;
    var4.soundEffectTime_1c_ = -0x1000;
    var4.velocityX_20_ = 0;
    var4.velocityY_24_ = 0;
    var4.velocityZ_28_ = 0;
    var4.positionX_2c_ = 0;
    var4.positionY_30_ = 0;
    var4.positionZ_34_ = 0;
    var4.rotationX_38_ = 0;
    var4.rotationY_3c_ = 0;
    var4.rotationZ_40_ = 0;
    var4.scaleX_44_ = 0x1000;
    var4.scaleY_48_ = 0x1000;
    var4.scaleZ_4c_ = 0x1000;
    var4.unknown_11_0_ = 0;
    var4.unknown_11_1_ = 0;
    var4.isClipped_11_2_ = 1;
    var4.unknown_11_3_ = 0;
    var4.unknown_11_4_ = 0;
    var4.unknown_11_5_ = 0;
    var4.unknown_11_6_ = 0;
    var4.unknown_11_7_ = 0;

    const Vector3fix& var5 =((Object3D*)var0)->MaybeGetShadowSource();
    var4.positionX_2c_ = var5.x;
    var4.positionY_30_ = var5.y;
    var4.positionZ_34_ = var5.z;
    var4.scaleX_44_ = var3;
    var4.scaleY_48_ = var3;
    var4.scaleZ_4c_ = var3;

    PlayEffect_02057fb4(var1, 2, &var4);
    PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 0x32, 0);

    var0->unknown_e0_3_ = 0;
}
