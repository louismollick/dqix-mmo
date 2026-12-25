#include <globaldefs.h>
#include "std_library_functions.h"
#include "Resource/GameStrings.h"

extern "C" int func_020420e8(char*, int);

extern char data_020ef6b5;
extern char gSubScreenMapLevelFormat_020ef6c5;

// USA: SetSubScreenMapLevel_02026470
extern "C" ARM void SetSubScreenMapLevel_02026470(void* display, int level) {
    if (level == 0) {
        strcpy((char*)display + 0x5f4, &data_020ef6b5);
    } else {
#if defined(jpn)
        sprintf((char*)display + 0x5f4, &gSubScreenMapLevelFormat_020ef6c5, level);
#else
        const char* levelPrefix = (const char*)((int)GetGameString((eGameString)(0x3f3)));
        sprintf((char*)display + 0x5f4, &gSubScreenMapLevelFormat_020ef6c5, levelPrefix, level);
#endif
    }
#if !defined(jpn)
    int levelWidth = func_020420e8((char*)display + 0x5f4, 0);
    *(int*)((char*)display + 0xbe4) += levelWidth + 4;
#endif
}
