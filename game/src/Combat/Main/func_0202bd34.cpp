#include <globaldefs.h>

struct LocalWireless_0202b2f0;
extern "C" signed char FindConsoleByProtagonistObjectIndex_0202bcbc(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex);
struct LocalWireless_0202b2f0;
extern "C" int GetConnectedConsoleMask_0202bc8c(struct LocalWireless_0202b2f0*);

// USA: IsLocalWirelessPlayerConnected_0202bd34
extern "C" ARM int IsLocalWirelessPlayerConnected_0202bd34(struct LocalWireless_0202b2f0* wireless, int protagonistObjectIndex) {
    int console = FindConsoleByProtagonistObjectIndex_0202bcbc(wireless, protagonistObjectIndex);
    if (console < 0) return 0;
    return (GetConnectedConsoleMask_0202bc8c((struct LocalWireless_0202b2f0*)wireless) & (1 << console)) != 0;
}
