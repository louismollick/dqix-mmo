#include <globaldefs.h>

void SleepCurrentContext(unsigned int);

// No host was ever found. Joining one waits as long as the link would have,
// then gives up.
// USA: func_0202b840
extern "C" ARM int func_0202b840(int*, int arg1) {
    if (arg1 < 0) {
        return 1;
    }
    for (int i = 0; i < 5000; i++) SleepCurrentContext(1);
    return 0;
}
