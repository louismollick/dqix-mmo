#include <globaldefs.h>
#include "std_library_functions.h"

// USA: AddFieldEncounterGroup_0209bd40
extern "C" ARM void AddFieldEncounterGroup_0209bd40(char* groups, int groupId) {
    int groupCount = *(int*)(groups + 0xc0);
    if (groupCount >= 6) return;
    memset(groups + groupCount * 0x20, 0, 0x20);
    *(short*)(groups + groupCount * 0x20) = groupId;
    *(int*)(groups + 0xc0) += 1;
}
