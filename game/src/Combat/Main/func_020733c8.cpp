#include <globaldefs.h>

struct Struct_020733c8 {
    char unknown_0_[8];
    int spawnTimer_8_;
};

// USA: ResetFieldMonsterSpawnTimer_020733c8
extern "C" ARM void ResetFieldMonsterSpawnTimer_020733c8(struct Struct_020733c8* activeZone) {
    if (activeZone != NULL) {
        activeZone->spawnTimer_8_ = 0;
    }
}
