#include <globaldefs.h>

// USA: SetChurchVisitType_ov003_02159174
extern "C" ARM void SetChurchVisitType_ov003_02159174(void* church, unsigned char visitType) {
    *((unsigned char*)church + 0x587) = visitType;
}
