#include <globaldefs.h>

#if defined(jpn)
#define REGION_OFFSET_0 0xe34
#else
#define REGION_OFFSET_0 0xeb8
#endif


struct Struct_ov000_02162d88 { char unknown_0_[2]; short monsterId_2_; };

// USA: FindEnemyModel_ov000_02162d88
extern "C" ARM void* FindEnemyModel_ov000_02162d88(void* battleScene, short monsterId) {
    int i;
    for (i = 0; i < 4; i++) {
        struct Struct_ov000_02162d88* enemyModel = *(struct Struct_ov000_02162d88**)((char*)battleScene + i * 4 + REGION_OFFSET_0);
        if (enemyModel == 0) continue;
        if (monsterId == enemyModel->monsterId_2_) return enemyModel;
    }
    return 0;
}
