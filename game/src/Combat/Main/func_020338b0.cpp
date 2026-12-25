#include <globaldefs.h>
extern "C" int GetFacingAngleToPosition_02032424(struct Struct_ov009_0218aa28*, struct Struct_ov009_0218aa28*);

struct Struct_02033834_2;
extern "C" void SetFacing_02033834(struct Struct_02033834_2*, int);

// USA: FacePosition_020338b0
extern "C" ARM void FacePosition_020338b0(unsigned char* object, int targetPosition) {
    int angle = GetFacingAngleToPosition_02032424((struct Struct_ov009_0218aa28*)(targetPosition), (struct Struct_ov009_0218aa28*)(object + 0x44));
    SetFacing_02033834((struct Struct_02033834_2*)object, angle);
}
