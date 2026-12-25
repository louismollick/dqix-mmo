#include <globaldefs.h>

struct Struct_ov027_021e3420_2 { void* pContext_0_; };
extern Struct_ov027_021e3420_2 gMultibootWorkerContext_ov027_021e3420;

// USA: IsMultibootWorkerStarted_ov027_021dd3b0
extern "C" ARM int IsMultibootWorkerStarted_ov027_021dd3b0(void) {
    return gMultibootWorkerContext_ov027_021e3420.pContext_0_ != 0;
}
