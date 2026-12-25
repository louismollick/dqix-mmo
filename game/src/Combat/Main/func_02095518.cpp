#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ResetQuestManager_02095518
extern "C" ARM void ResetQuestManager_02095518(char* questManager) {
    *(int*)(questManager + 0xa0) = 0;
    *(int*)(questManager + 0xa4) = 0;
    *(int*)(questManager + 0xa8) = 0;
    *(int*)(questManager + 0x4c4) = -1;
    memset(questManager, 0, 0xa0);
    memset(questManager + 0xac, 0xff, 0xcc);
    memset(questManager + 0x178, 0, 0x330);
    memset(questManager + 0x4a8, 0, 0x1a);
}
