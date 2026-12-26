#include <globaldefs.h>

void SleepCurrentContext(unsigned int);

// As func_0202b840, for a host chosen by its address.
// USA: func_0202b900
extern "C" ARM int func_0202b900(int*, unsigned char*) {
    for (int i = 0; i < 5000; i++) SleepCurrentContext(1);
    return -1;
}
