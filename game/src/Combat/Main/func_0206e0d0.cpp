#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearStoryStepFlags_0206e0d0
extern "C" ARM void ClearStoryStepFlags_0206e0d0(char* flagManager, int storyRecordIndex) {
    char* storyRecord = flagManager + storyRecordIndex * 0x1c;
    memset(storyRecord + 0x10, 0, 4);
    memset(storyRecord + 0x14, 0, 8);
}
