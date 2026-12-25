#include <globaldefs.h>

enum { Enum_020535c8_380 = 0x17c };

// USA: IsPerformingGesture_020535c8
extern "C" ARM int IsPerformingGesture_020535c8(signed char* gameObject) {
    return gameObject[Enum_020535c8_380] > 0;
}
