#include <globaldefs.h>
#include "Resource/ActionDataTables.h"

extern ActionTables_02108e10 gActionTables_02108e10;

// USA: GetActionTables_020797dc
extern "C" ARM ActionTables_02108e10* GetActionTables_020797dc(void) {
    return &gActionTables_02108e10;
}
