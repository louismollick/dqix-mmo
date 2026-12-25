#include <globaldefs.h>

extern int data_020e88c0[];

// USA: GetStanceDamageMultiplier_02074938
extern "C" ARM int GetStanceDamageMultiplier_02074938(int stance) {
    return data_020e88c0[stance];
}
