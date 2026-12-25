#include <globaldefs.h>
#include "std_library_functions.h"

extern char gUnknownMapNameText_020ef6bc;

extern "C" {
    int func_020420e8(char*, int);
}

// USA: SetSubScreenMapName_02026428
extern "C" ARM void SetSubScreenMapName_02026428(void* display, const char* mapName) {
    if (mapName == NULL)
        strcpy((char*)display + 0x5b4, &gUnknownMapNameText_020ef6bc);
    else
        strcpy((char*)display + 0x5b4, mapName);
#if !defined(jpn)
    *(int*)((char*)display + 0xbe4) = func_020420e8((char*)display + 0x5b4, 0);
#endif
}
