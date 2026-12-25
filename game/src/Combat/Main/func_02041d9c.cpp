#include <globaldefs.h>



extern char gFontSizeTagFormat_020eff43;
extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(char* arg0, const char* arg1, ...);

// USA: AppendFontSizeTag_02041d9c
extern "C" ARM int AppendFontSizeTag_02041d9c(char* buffer, int fontSize) {
    char* end = buffer + func_020d2ff0(buffer);
    return (end + sprintf(end, &gFontSizeTagFormat_020eff43, fontSize)) - buffer;
}
