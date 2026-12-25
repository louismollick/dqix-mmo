#include <globaldefs.h>
#include "Resource/MessageUpdate.h"
#include "std_library_functions.h"

enum { Enum_02044420_65312 = 0xff20 };

// USA: GetControlCodeParamCount_02044420
extern "C" ARM int GetControlCodeParamCount_02044420(void* arg0, void* arg1) {
    unsigned short var0;
    int var1 = 0;
    memcpy(&var0, arg1, 2);
    if (!IsControlCode_02044494(arg0, &var0)) {
        return 0;
    }
    switch (var0) {
    case Enum_02044420_65312 + 0:
    case Enum_02044420_65312 + 1:
    case Enum_02044420_65312 + 3:
    case Enum_02044420_65312 + 4:
        var1 = 1;
        break;
    case Enum_02044420_65312 + 2:
    case Enum_02044420_65312 + 5:
        var1 = 2;
        break;
    }
    return var1;
}
