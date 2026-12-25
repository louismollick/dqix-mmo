#include <globaldefs.h>
#include "Grotto/Main/ActiveGrottoClass.h"

extern "C" void* GetZone3D_02012fe4(void);

// USA: func_ov001_02161f64
extern "C" ARM int func_ov001_02161f64(void) {
    ActiveGrottoClass* var0 = (ActiveGrottoClass*)((char*)GetZone3D_02012fe4() + 0x23ec);
    var0->unknown_260_[1] = 1;
    return 1;
}
