#include <globaldefs.h>

struct Struct_ov000_02184288_4 {
    int unknown_0_;
    void* listedEnemyCount_4_;
    int unknown_8_;
};
extern struct Struct_ov000_02184288_4 data_ov000_02184288;

// USA: SetListedEnemyCount_ov000_021744f4
extern "C" ARM void SetListedEnemyCount_ov000_021744f4(int battleUI, void* listedEnemyCount) {
    data_ov000_02184288.listedEnemyCount_4_ = listedEnemyCount;
}
