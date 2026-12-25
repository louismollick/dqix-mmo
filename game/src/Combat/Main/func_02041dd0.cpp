#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern "C" int sprintf(void* arg0, const void* arg1);

extern char gWhiteColorTag_020eff4d;
extern char gOrangeColorTag_020eff57;
extern char gYellowColorTag_020eff61;
extern char gRedColorTag_020eff6b;

// USA: AppendHPColorTag_02041dd0
extern "C" ARM int AppendHPColorTag_02041dd0(char* buffer, int hpLevel) {
    char* end = buffer + func_020d2ff0(buffer);
    switch (hpLevel) {
        case 0:
            end += sprintf(end, &gWhiteColorTag_020eff4d);
            break;
        case 5:
            end += sprintf(end, &gOrangeColorTag_020eff57);
            break;
        case 4:
            end += sprintf(end, &gYellowColorTag_020eff61);
            break;
        case 6:
            end += sprintf(end, &gRedColorTag_020eff6b);
            break;
        default:
            break;
    }
    return end - buffer;
}
