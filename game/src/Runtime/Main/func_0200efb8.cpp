#include <globaldefs.h>

typedef void (*Type_0200df80)(void);
extern Type_0200df80 gExceptionFailureHandlers_020ef070;

// USA: CallExceptionFailureHandler_0200efb8
extern "C" ARM void CallExceptionFailureHandler_0200efb8(void) {
    gExceptionFailureHandlers_020ef070();
}
