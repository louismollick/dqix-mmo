#include <globaldefs.h>
#include "GameState/GameState.h"
#include "GameState/Field3b0.h"
#include "Graphics/Vector.h"
#include "std_library_functions.h"
#include "Combat/Overlay_1/EventArgs.h"

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

extern "C" float GetScriptValueAsFloat_ov017_021d6110(void*);
extern "C" int GetScriptValueAsInt_ov017_021d60f4(void*);
extern "C" void QueueCameraMoveCommand_ov001_02158f64(void* cameraCommandPlayer, Struct_ov001_02158efc eye, Struct_ov001_02158efc target, int duration, int isEyePlacedByOrbit, int isSnappedToEnd);

struct Struct_ov001_02165880_33 { char unknown_0_[0x24]; void* pCameraCommandPlayer_24_; };
extern Struct_ov001_02165880_33 data_ov001_02165880 __attribute__((aligned(4)));

static inline int inline_ov001_0215dbd0(int arg0, int arg1) {
    return (int)(((long long)arg0 * arg1 + 0x800) >> 12);
}

// USA: RunMoveCameraTargetScriptCommand_ov001_0215dbd0
extern "C" ARM int RunMoveCameraTargetScriptCommand_ov001_0215dbd0(void* args) {
    GameState* gameState = GameState::GetInstance();
    Struct_ov001_02158efc eye;
    memset(&eye, 0, 0xc);
    Struct_ov001_02158efc target;
    memset(&target, 0, 0xc);
    target.x_0_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110(args));
    target.y_4_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)args + 0x8));
    target.z_8_ = (int)(4096.0f * GetScriptValueAsFloat_ov017_021d6110((char*)args + 0x10));

    Vector3fix orbit = *(Vector3fix*)((char*)func_020100bc(gameState) + 0x70);
    Vector3fix offset;
    offset.x = 0;
    offset.y = orbit.y;
    offset.z = fix32_Sqrt(inline_ov001_0215dbd0(orbit.z, orbit.z) - inline_ov001_0215dbd0(orbit.y, orbit.y));

    Matrix4x3 rotation = RotationMatrixY(orbit.x);
    Mat4x3_ApplyToVector(&offset, &rotation, &offset);
    Vector3fix_Add((Vector3fix*)&target, &offset, (Vector3fix*)&eye);

    int duration = GetScriptValueAsInt_ov017_021d60f4((char*)args + 0x18);
    QueueCameraMoveCommand_ov001_02158f64(data_ov001_02165880.pCameraCommandPlayer_24_, eye, target, duration, 1, 0);
    return 1;
}
