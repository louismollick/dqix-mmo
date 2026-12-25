#include <globaldefs.h>
#include "Resource/StringList.h"

extern "C" void* func_020e52a0(void* arg0, int arg1);

// USA: FindNounInTable_020e5294
extern "C" ARM void* FindNounInTable_020e5294(void* nounTable, int nounId) {
    return func_020e52a0(nounTable, nounId);
}
