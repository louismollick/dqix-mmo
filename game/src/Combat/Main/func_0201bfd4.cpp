#include <globaldefs.h>
#include "World/ZoneLifecycle.h"
extern "C" int func_0201b588(int);
#include "GameState/GameState.h"
#include "Grotto/Main/GrottoStruct.h"

extern unsigned short gZone3D_020fb3f0;

// USA: ClearMapBossDefeatOutsideGrotto_0201bfd4
extern "C" ARM void ClearMapBossDefeatOutsideGrotto_0201bfd4(Zone3D* zone) {
    GrottoStruct* grotto = GameState::GetInstance()->GetGrottoStruct();
    if (func_0201b588((int)(gZone3D_020fb3f0)) != 0) return;
    if (grotto->unknown_0[4] != 0) {
        grotto->unknown_0[3] = 0;
        grotto->unknown_0[4] = 0;
    }
}
