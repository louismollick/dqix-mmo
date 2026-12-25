#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern "C" const char gEntryOutlineTagFormat_020efefb[];

// USA: AppendEntryOutlineTag_02041c64
extern "C" ARM int AppendEntryOutlineTag_02041c64(char* buffer, int entryWidth, int leftMargin, int topMargin, int rightMargin, int bottomMargin) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, gEntryOutlineTagFormat_020efefb, entryWidth, leftMargin, topMargin, rightMargin, bottomMargin)) - buffer;
}
