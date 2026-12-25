#include <globaldefs.h>

#include "Resource/GameResources.h"
#include "Combat/MapDisplay.h"
extern "C" int GetZone3D_02012fe4(void);
extern "C" int sprintf(char* arg0, const char* arg1, ...);

struct Struct_020dc3d4;
extern "C" void QueueMinimapArchiveLoad_020e063c(Struct_020dc3d4* subScreenDisplay, int archivePath, int fileName);

extern char gMinimapFileNameFormat_020f2948[];
extern char gMinimapArchivePath_020f294f[];

// USA: func_020dc3d4
extern "C" ARM void func_020dc3d4(void) {
    char var0[0x18];
    GameResources* var1 = GetGameResources();
    Struct_02020554* var2 = var1->unknown_ptr_36d0;
    ResetSubScreenDisplay_02020720(var2);
    sprintf(var0, gMinimapFileNameFormat_020f2948, GetZone3D_02012fe4() + 0x26);
    QueueMinimapArchiveLoad_020e063c((Struct_020dc3d4*)var2, (int)gMinimapArchivePath_020f294f, (int)var0);
}
