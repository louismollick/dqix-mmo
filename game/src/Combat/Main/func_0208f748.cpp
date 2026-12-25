#include <globaldefs.h>
#include "GameState/GameState.h"
#include "Grotto/Main/GrottoStruct.h"
#include "Resource/GameResources.h"

#if defined(jpn)
#define func_0202ae18 func_0202a9d0
#endif

extern "C" void* GetZone3D_02012fe4(void* arg0);
struct Vector3i;
extern "C" void* func_0202ae18(void);
extern int data_020e8d48;

struct Struct_0208f748 { int unknown_0_, unknown_4_, unknown_8_; };
struct Struct_0208f748_2 { char unknown_0_[0xc]; unsigned char zoneType_c_0_:4; };

// USA: ShowGrottoEntrance_0208f748
extern "C" ARM int ShowGrottoEntrance_0208f748(unsigned char* grottoEntrance) {
    void* zone = GetZone3D_02012fe4(grottoEntrance);
    Struct_0208f748_2* currentMap = (Struct_0208f748_2*)*(void**)((char*)zone + 8);
    if (currentMap->zoneType_c_0_ != 0) return 0;
    GameState* gameState = GameState::GetInstance();
    gameState->GetProtagonist();
    ((int)GetGameResources());
    func_0202ae18();
    GrottoStruct* grotto = gameState->GetGrottoStruct();
    Struct_0208f748 entrancePosition;
    *(Vector3i*)((int*)&entrancePosition) = *(Vector3i const*)(&grotto->entranceX);
    Struct_0208f748 scale = *(Struct_0208f748*)&data_020e8d48;
    *(Vector3i*)((int*)(grottoEntrance + 0x4c)) = *(Vector3i const*)((int*)&entrancePosition);
    ((Object3D*)(grottoEntrance + 8))->SetScale((Vector3i const*)&scale);
    ((Object3D*)(grottoEntrance + 8))->MaybeSetBCFGAnimation(0, 0);
    ((Object3D*)(grottoEntrance + 8))->MakeVisible();
    grottoEntrance[0xb6] = 1;
    return 1;
}
