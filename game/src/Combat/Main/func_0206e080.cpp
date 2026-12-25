#include <globaldefs.h>
#include "std_library_functions.h"

// USA: ClearStoryChapterFlags_0206e080
extern "C" ARM void ClearStoryChapterFlags_0206e080(char* flagManager, int storyRecordIndex) {
    char* storyRecord = flagManager + storyRecordIndex * 0x1c;
    memset(storyRecord + 0x3, 0, 4);
    memset(storyRecord + 0x8, 0, 8);
    memset(storyRecord + 0x10, 0, 4);
    memset(storyRecord + 0x14, 0, 8);
}
