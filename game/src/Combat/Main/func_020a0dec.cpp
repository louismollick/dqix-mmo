#include <globaldefs.h>

struct Struct_0202ef14_2 {
    int motionType_0_;
};

typedef void (Struct_0202ef14_2::*Type_0202ef14)();

struct Struct_020e8f08 {
    Type_0202ef14 updateMethods_0_[3];
};

extern const Struct_020e8f08 data_020e8f08;

// USA: UpdateCameraMotion_020a0dec
extern "C" ARM void UpdateCameraMotion_020a0dec(Struct_0202ef14_2* motion) {
    Struct_020e8f08 methodTable = data_020e8f08;
    (motion->*methodTable.updateMethods_0_[motion->motionType_0_])();
}
