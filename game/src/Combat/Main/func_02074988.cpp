#include <globaldefs.h>

extern int gMonsterChanceRates_020e88e4[];

// USA: GetMonsterChanceRate_02074988
extern "C" ARM int GetMonsterChanceRate_02074988(int rateClass) {
    if (rateClass < 0) return 0;
    if (rateClass > 4) return 0;
    return gMonsterChanceRates_020e88e4[rateClass];
}
