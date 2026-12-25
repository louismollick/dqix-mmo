#include <globaldefs.h>
#include "std_library_functions.h"

extern signed char data_020efc18;
extern char gTalkDownRightAnimationName_020efd54[];
extern char gTalkDownLeftAnimationName_020efd60[];
extern char gTalkLeftDownAnimationName_020efd6c[];
extern char gTalkRightDownAnimationName_020efd78[];
extern char gReturnAnimationSuffix_020efd84[];

extern "C" float _fflt(int arg0);
extern "C" float _fsub(float arg0, float arg1);
extern "C" int _ffix(float arg0);

extern "C" void DisableCameraTurning_020a27b8(unsigned char* camera);
extern "C" int GetCameraYaw_0202e7f0(void* camera);
extern "C" void EnableCameraTurning_020a27ac(void* camera);
struct Struct_0203ca24;
extern "C" void func_0203cedc(struct Struct_0203ca24* arg0, int arg1, int arg2);
struct Struct_0203ca24_2;
extern "C" void SetNPCSpriteAnimationByName_0203f1e4(struct Struct_0203ca24_2* sprite, const char* animationName);

enum { Enum_0203ca24_m1 = -1 };

struct Struct_0203ca24_3 {
    char unknown_0_[0x4];
    int unknown_4_;
    char unknown_8_[0x5c - 0x8];
    int unknown_5c_;
    char unknown_60_[0x94 - 0x60];
    unsigned char unknown_94_;
    char unknown_95_[0x98 - 0x95];
    int unknown_98_;
};

// USA: func_0203ca24
extern "C" ARM void func_0203ca24(struct Struct_0203ca24_3* arg0, void* arg1) {
    char var0[20];
    int var1;
    int var2;
    signed char var3;

    DisableCameraTurning_020a27b8((unsigned char*)arg1);
    var1 = GetCameraYaw_0202e7f0(arg1);
    var2 = _ffix(_fsub(25736.0f, _fflt(1608)));
    memset(var0, 0, 19);

    var3 = data_020efc18;
    if (var3 > Enum_0203ca24_m1) {
        if (var3 == 0) {
            goto pathB;
        }
    }
    if (var1 >= 1608) {
        if (var2 > var1) {
            goto pathC;
        }
    }

pathB:
    if (arg0->unknown_98_ > arg0->unknown_4_) {
        memcpy(var0, gTalkDownRightAnimationName_020efd54, 11);
    } else {
        memcpy(var0, gTalkDownLeftAnimationName_020efd60, 11);
    }
    data_020efc18 = 0;
    goto tail;

pathC:
    if (var3 > Enum_0203ca24_m1) {
        if (var3 == 1) {
            goto path1;
        }
    }
    if (var1 >= 12868) {
        goto path2;
    }

path1:
    memcpy(var0, gTalkLeftDownAnimationName_020efd6c, 11);
    data_020efc18 = 1;
    goto tail;

path2:
    memcpy(var0, gTalkRightDownAnimationName_020efd78, 11);
    data_020efc18 = 2;

tail:
    if (arg0->unknown_5c_ & 0x20) {
        memcpy((char*)var0 + 11, gReturnAnimationSuffix_020efd84, 7);
        var0[19] = 0;
        arg0->unknown_94_--;
        if (arg0->unknown_94_ == 0) {
            func_0203cedc((struct Struct_0203ca24*)arg0, 0, 0);
            arg0->unknown_94_ = 0xf;
            EnableCameraTurning_020a27ac(arg1);
            data_020efc18 = -1;
        }
    }

    SetNPCSpriteAnimationByName_0203f1e4((struct Struct_0203ca24_2*)arg0, var0);
}
