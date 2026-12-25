#include <globaldefs.h>
#include "Resource/GameResources.h"

struct Struct_02022d78;
extern "C" void StartMapDisplayMode_02022d78(struct Struct_02022d78*, int);

// USA: ShowTreasureMapDisplay_020dc3b8
extern "C" ARM void ShowTreasureMapDisplay_020dc3b8(void) {
    StartMapDisplayMode_02022d78((struct Struct_02022d78*)GetGameResources()->unknown_ptr_36d0, 2);
}
