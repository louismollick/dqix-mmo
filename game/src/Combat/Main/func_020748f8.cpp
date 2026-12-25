#include <globaldefs.h>

// USA: GetMonsterCritRate_020748f8
extern "C" ARM float GetMonsterCritRate_020748f8(float actionCritScale, unsigned int hitCount) {
    float baseRate = 0.0f;
    float hitScale = 1.0f / hitCount;
    return baseRate * actionCritScale * hitScale;
}
