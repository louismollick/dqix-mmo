#include <globaldefs.h>

// USA: SetPartyMemberFieldAbsence_02053ec8
extern "C" ARM void SetPartyMemberFieldAbsence_02053ec8(void* member, int fieldAbsence) {
    *(int*)((char*)member + 0x158) = fieldAbsence;
}
