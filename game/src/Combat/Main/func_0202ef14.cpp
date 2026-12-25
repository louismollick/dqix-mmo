#include <globaldefs.h>

struct Struct_0202ef14_2 {
    int motionType_0_;
};

extern "C" int IsCameraMotionActive_020a10a8(int*);
extern "C" void UpdateCameraMotion_020a0dec(struct Struct_0202ef14_2*);
extern "C" void func_0202e894(void*, int);
int fix32ReduceAngle0To2Pi(int);

struct Struct_0202ef14 {
    char unknown_0_[0x168];
};

typedef void (Struct_0202ef14::*Type_02013158)(void*);

struct Struct_020e73cc {
    Type_02013158 setters_0_[3];
};

extern const Struct_020e73cc gCameraMotionSetterMethods_020e73cc;
extern const Struct_020e73cc gCameraOrbitMotionSetterMethods_020e73e4;

// USA: UpdateCameraMotions_0202ef14
extern "C" ARM void UpdateCameraMotions_0202ef14(struct Struct_0202ef14* camera) {
    char* cameraBytes = (char*)camera;
    unsigned int flags = *(unsigned int*)(cameraBytes + 0x168);
    struct Struct_0202ef14_2* motions[3];
    motions[0] = (struct Struct_0202ef14_2*)(cameraBytes + 0x16c);
    motions[1] = (struct Struct_0202ef14_2*)(cameraBytes + 0x194);
    motions[2] = (struct Struct_0202ef14_2*)(cameraBytes + 0x1bc);

    int i;
    if (flags & 2) {
        struct Struct_020e73cc orbitTargetSetters = gCameraOrbitMotionSetterMethods_020e73e4;
        for (i = 0; i < 3; i++) {
            if (IsCameraMotionActive_020a10a8((int*)motions[i])) {
                UpdateCameraMotion_020a0dec(motions[i]);
                void* motionValue = (void*)((char*)motions[i] + 4);
                (camera->*orbitTargetSetters.setters_0_[i])(motionValue);
            }
        }
    } else {
        struct Struct_020e73cc setters = gCameraMotionSetterMethods_020e73cc;
        for (i = 0; i < 3; i++) {
            if (IsCameraMotionActive_020a10a8((int*)motions[i])) {
                UpdateCameraMotion_020a0dec(motions[i]);
                void* motionValue = (void*)((char*)motions[i] + 4);
                (camera->*setters.setters_0_[i])(motionValue);
            }
        }
    }

    if (*(unsigned short*)(cameraBytes + 0x1ee) != 0) {
        *(unsigned short*)(cameraBytes + 0x1ee) -= 1;
        *(unsigned short*)(cameraBytes + 0x7c) = (unsigned short)(*(short*)(cameraBytes + 0x7c) + *(short*)(cameraBytes + 0x1ec));
    }

    if (*(unsigned short*)(cameraBytes + 0x210) != 0) {
        *(unsigned short*)(cameraBytes + 0x210) -= 1;
        func_0202e894(cameraBytes, *(short*)(cameraBytes + 0x20e));
    }

    if (*(unsigned short*)(cameraBytes + 0x216) != 0) {
        *(unsigned short*)(cameraBytes + 0x216) -= 1;
        *(unsigned short*)(cameraBytes + 0x212) = (unsigned short)fix32ReduceAngle0To2Pi(*(short*)(cameraBytes + 0x212) + *(short*)(cameraBytes + 0x214));
    }
}
