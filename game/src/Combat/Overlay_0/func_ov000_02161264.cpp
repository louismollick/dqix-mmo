#include <globaldefs.h>

#define REGION_OFFSET_0 0x55f4

// USA: IsBattleSceneFinished_ov000_02161264
extern "C" ARM int IsBattleSceneFinished_ov000_02161264(void* battleScene) {
    return *(int*)((char*)battleScene + REGION_OFFSET_0) & 0x400;
}
