#include <globaldefs.h>
#include "World/Object3D.h"

extern "C" void _ZN8Object3D14ShallowCloneToEPS_(void* source, void* clone);

struct Struct_02048588 {
    unsigned char unknown_0_[0x10];
    unsigned int unknown_10_0_ : 27;
    unsigned int isHiddenOnDefeat_13_3_ : 1;
    unsigned int unknown_13_4_ : 4;
};

// USA: CloneEnemyObject_02048588
extern "C" ARM void CloneEnemyObject_02048588(unsigned char* sourceObject, unsigned char* clone) {
    _ZN8Object3D14ShallowCloneToEPS_(sourceObject, clone);
    *(int*)(clone + 0x148) = *(int*)(sourceObject + 0xb0);
    *(int*)(clone + 0x144) = *(int*)(sourceObject + 0xac);
    int* battleState = *(int**)(clone + 0x13c);
    if (battleState != 0) {
        *battleState = *(int*)(sourceObject + 0xb4);
    }
    *(int*)(clone + 0x134) = *(int*)(sourceObject + 0xb0) + 0x2c;
    if (((Object3D*)sourceObject)->GetFlags() & 0x20000000) {
        ((Object3D*)clone)->EnableFlag(0x20000000);
    }
    Struct_02048588* battleData = *(Struct_02048588**)(sourceObject + 0xb0);
    unsigned int isHiddenOnDefeat = battleData->isHiddenOnDefeat_13_3_;
    if (isHiddenOnDefeat) {
        *(clone + 0xc2) &= ~0x10;
    } else {
        *(clone + 0xc2) |= 0x10;
    }
    void* monsterData = *(void**)(sourceObject + 0xac);
    *(short*)(clone + 0x18e) = *(short*)((char*)monsterData + 0x12);
}
