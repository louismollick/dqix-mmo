#include <globaldefs.h>

struct Struct_ov000_02184288_4 {
    int unknown_0_;
    void* listedEnemyCount_4_;
    int unknown_8_;
};
extern struct Struct_ov000_02184288_4 data_ov000_02184288;

// USA: GetListedEnemyCount_ov000_02174504
extern "C" ARM void* GetListedEnemyCount_ov000_02174504(void) {
    return data_ov000_02184288.listedEnemyCount_4_;
}
