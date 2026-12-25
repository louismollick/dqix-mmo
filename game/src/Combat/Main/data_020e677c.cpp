#include <globaldefs.h>

#pragma define_section initcode ".init" RX

struct SafeAllocator;
extern "C" void InitLoadingIndicatorAllocator_020dbc48(struct SafeAllocator* allocator);

extern struct SafeAllocator gLoadingIndicator_0214e4c8;

// USA: func_020e677c
extern "C" __declspec(initcode) ARM void __sinit_020e677c(void) {
    InitLoadingIndicatorAllocator_020dbc48(&gLoadingIndicator_0214e4c8);
}
