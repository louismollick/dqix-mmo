#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern "C" int func_020420e8(char* arg0, int arg1);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern char gXOffsetTagFormat_020efe91;

// USA: AppendTextCenteredInWidth_02042084
extern "C" ARM int AppendTextCenteredInWidth_02042084(char* buffer, char* text, int availableWidth, int arg3) {
#if defined(jpn)
    int doubleTextWidth = func_020d2ff0(text);
    doubleTextWidth *= arg3;
    int xOffset = ((availableWidth - (doubleTextWidth >> 1)) >> 1) + 1;
#else
    int textWidth = func_020420e8(text, arg3);
    int xOffset = ((availableWidth - textWidth) >> 1) + 1;
#endif
    sprintf(buffer + func_020d2ff0(buffer), &gXOffsetTagFormat_020efe91, xOffset);
    sprintf(buffer + func_020d2ff0(buffer), text);
    return func_020d2ff0(buffer);
}
