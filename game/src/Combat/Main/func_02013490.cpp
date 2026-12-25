#include <globaldefs.h>
#include "World/BmdjScriptNode.h"
#include "std_library_functions.h"

#if defined(jpn)
#define func_02013490 func_02013258
#endif

// USA: func_02013490
extern "C" ARM void func_02013490(GrottoTile_02013490* arg0) {
    arg0->pBMDJStruct_0_ = NULL;
    arg0->rotationAngle_38_ = 0;
    arg0->featurePlacement_4_.unknown_0_ = 0;
    memset(arg0->featurePlacement_4_.directionBitmasks, 0, sizeof(arg0->featurePlacement_4_.directionBitmasks));
    memset(arg0->featurePlacement_4_.tilename, 0, sizeof(arg0->featurePlacement_4_.tilename));
    Mat3x3_WriteIdentity(&arg0->rotation_14_);
    arg0->position_3c_.x = 0;
    arg0->position_3c_.y = 0;
    arg0->position_3c_.z = 0;
}
