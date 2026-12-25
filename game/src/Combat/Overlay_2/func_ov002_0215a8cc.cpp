#include <globaldefs.h>
#include "Resource/GameResources.h"

extern "C" void ClearSavedMenuCursors_ov002_0215a920(void*);

#if defined(jpn)
#define RG(usa, jpn) (jpn)
#else
#define RG(usa, jpn) (usa)
#endif

// USA: RestoreMenuCursors_ov002_0215a8cc
extern "C" ARM int RestoreMenuCursors_ov002_0215a8cc(char* menu) {
    if (*(unsigned char*)(menu + 0x2000 + RG(0x53c, 0x364)) == 0) return 0;
    unsigned int mainCursorIndex = *(unsigned int*)(menu + 0x2000 + RG(0x540, 0x368));
    *(short*)(menu + RG(0x1b00 + 0xe0, 0x1a00 + 0xa8)) = (short)mainCursorIndex;
    void* savedCursors = (void*)(menu + RG(0x13c + 0x2400, 0x364 + 0x2000));
    unsigned int miscCursorIndex = *(unsigned int*)(menu + 0x2000 + RG(0x544, 0x36c));
    *(short*)(menu + RG(0x1b00 + 0xfe, 0x1a00 + 0xc6)) = (short)miscCursorIndex;
    ClearSavedMenuCursors_ov002_0215a920(savedCursors);
    char* resources = (char*)GetGameResources();
    void* fieldMenuTask = *(void**)(resources + 0x3000 + RG(0x71c, 0x50c));
    ClearSavedMenuCursors_ov002_0215a920((char*)fieldMenuTask + 0x24);
    return 1;
}
