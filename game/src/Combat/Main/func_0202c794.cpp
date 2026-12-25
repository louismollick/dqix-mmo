#include <globaldefs.h>

extern "C" void ResetLocalWireless_0202aec0(void* wireless);

// USA: ConstructLocalWireless_0202c794
extern "C" ARM void* ConstructLocalWireless_0202c794(void* wireless) {
    ResetLocalWireless_0202aec0(wireless);
    return wireless;
}
