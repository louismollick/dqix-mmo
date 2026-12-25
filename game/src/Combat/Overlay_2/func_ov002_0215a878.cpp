#include <globaldefs.h>
#include "Resource/GameResources.h"

#if defined(jpn)
#define RG(usa, jpn) (jpn)
#else
#define RG(usa, jpn) (usa)
#endif

// USA: SaveMenuCursors_ov002_0215a878
extern "C" ARM void SaveMenuCursors_ov002_0215a878(char* menu) {
    short mainCursorIndex = *(short*)(menu + RG(0x1b00 + 0xe0, 0x1a00 + 0xa8));
    *(unsigned int*)(menu + 0x2000 + RG(0x540, 0x368)) = mainCursorIndex;
    short miscCursorIndex = *(short*)(menu + RG(0x1b00 + 0xfe, 0x1a00 + 0xc6));
    *(unsigned int*)(menu + 0x2000 + RG(0x544, 0x36c)) = miscCursorIndex;
    *(unsigned char*)(menu + 0x2000 + RG(0x53c, 0x364)) = 1;
    char* resources = (char*)GetGameResources();
    char* fieldMenuTask = *(char**)(resources + 0x3000 + RG(0x71c, 0x50c));
    *(unsigned char*)(fieldMenuTask + 0x24) = *(unsigned char*)(menu + 0x2000 + RG(0x53c, 0x364));
    *(unsigned int*)(fieldMenuTask + 0x28) = *(unsigned int*)(menu + 0x2000 + RG(0x540, 0x368));
    *(unsigned int*)(fieldMenuTask + 0x2c) = *(unsigned int*)(menu + 0x2000 + RG(0x544, 0x36c));
}
