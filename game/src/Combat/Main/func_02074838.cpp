#include <globaldefs.h>
#include "Util/Random.h"

// USA: RollCriticalDamage_02074838
extern "C" ARM float RollCriticalDamage_02074838(int criticalBase, int isAttackStatUsed, struct Random* random) {
    if (random == NULL) {
        random = &data_02108ddc;
    }
    if (isAttackStatUsed != 0) {
        return (float)criticalBase * NextRandomFloatBetween(random, 0.95f, 1.05f);
    }
    return (float)criticalBase * NextRandomFloatBetween(random, 1.5f, 2.0f);
}
