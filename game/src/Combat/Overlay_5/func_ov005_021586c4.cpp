#include <globaldefs.h>
#include "GameState/Field3b0.h"

#if defined(jpn)
enum { Enum_ov005_021586c4_1276 = 0x4f8 };
#else
enum { Enum_ov005_021586c4_1276 = 0x4fc };
#endif

#include <GameState/GameState.h>
#include <Graphics/Vector.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ec84 func_0202e7f4
#endif

#if defined(jpn)
#define func_020100bc func_0200ff18
#endif

#if defined(jpn)
#define func_0200b454 func_0200b318
#endif

struct Struct_ov005_0215690c { char unknown_0_[Enum_ov005_021586c4_1276]; int memberIndex_4fc_; };
struct Struct_ov005_0215690c_2 { char unknown_0_[0x50]; Vector3fix rotation_50_; };
struct Struct_02015ef4;
struct Struct_ov005_0215cc2c { int z_0_; int unknown_4_[2]; };
extern "C" Struct_ov005_0215690c* GetEquipMenu_ov017_021a193c(int*);
extern "C" Struct_ov005_0215690c_2* func_ov023_021e4e20(Struct_ov005_0215690c*);
extern "C" int func_0202ec84(void*, Struct_02015ef4*, int*, int*);
extern "C" double func_0200b454(double);
extern const Vector3fix gEquipMenuModelTouchPoints_ov005_0215cc24[8];
extern const Struct_ov005_0215cc2c data_ov005_0215cc2c[8];
extern const unsigned char gEquipMenuRowsByModelPoint_ov005_0215cbf4[8];

// USA: FindEquipMenuRowByModelTouch_ov005_021586c4
extern "C" ARM int FindEquipMenuRowByModelTouch_ov005_021586c4(void*, int touchX, int touchY) {
    GameState* gameState = GameState::GetInstance();
    void* camera;
    int i;
    Struct_ov005_0215690c* equipMenu = GetEquipMenu_ov017_021a193c((int*)GetGameResources()->unknown_ptr_array_36fc[3]);
    int memberIndex = equipMenu->memberIndex_4fc_;
    if (touchX > 0 && touchX < 128) {
        int pointScreenX[8];
        int pointScreenY[8];
        camera = func_020100bc(gameState);
        Matrix4x3 rotationMatrix;
        Vector3fix rotatedPoints[8];
        rotationMatrix = RotationMatrixY(func_ov023_021e4e20(equipMenu)->rotation_50_.y);
        for (i = 0; i < 8; i++) {
            Mat4x3_ApplyToVector(&gEquipMenuModelTouchPoints_ov005_0215cc24[i], &rotationMatrix, &rotatedPoints[i]);
            func_0202ec84(camera, (Struct_02015ef4*)&rotatedPoints[i], &pointScreenX[i], &pointScreenY[i]);
        }
        GetPartyMemberBaseByIndex_0200ff1c(gameState, memberIndex);
        int nearCount = 0;
        float touchRadii[8];
        int nearPoints[8];
        for (int j = 0; j < 8; j++) {
            touchRadii[j] = 20.0f;
            int distanceY = touchY - pointScreenY[j];
            int distanceX = touchX - pointScreenX[j];
            if ((float)func_0200b454(distanceX * distanceX + distanceY * distanceY) < touchRadii[j]) nearPoints[nearCount++] = j;
        }
        if (nearCount > 0) {
            int frontPoint = nearPoints[0];
            int frontZ = data_ov005_0215cc2c[frontPoint].z_0_;
            for (int j = 1; j < nearCount; j++) {
                int nearPoint = nearPoints[j];
                if (frontZ < data_ov005_0215cc2c[nearPoint].z_0_) {
                    frontPoint = nearPoint;
                    frontZ = data_ov005_0215cc2c[nearPoint].z_0_;
                }
            }
            return gEquipMenuRowsByModelPoint_ov005_0215cbf4[frontPoint];
        }
    }
    return 255;
}
