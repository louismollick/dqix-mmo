#include <globaldefs.h>

typedef int (*Type_020db894)(void);
extern Type_020db894 gReadScreenLayersProcs_020f28fc[];

struct Struct_020db894 { char unknown_0_[0x5c]; int savedScreenLayers_5c_[2]; };

// USA: SaveScreenLayers_020db964
extern "C" ARM void SaveScreenLayers_020db964(struct Struct_020db894* indicator) {
    int i;
    for (i = 0; i < 2; i++) {
        int screenLayers = gReadScreenLayersProcs_020f28fc[i]();
        if (screenLayers != 0x10) {
            if (screenLayers != indicator->savedScreenLayers_5c_[i]) {
                indicator->savedScreenLayers_5c_[i] = screenLayers;
            }
        }
    }
}
