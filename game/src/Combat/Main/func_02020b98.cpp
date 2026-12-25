#include <globaldefs.h>
#if defined(jpn)
enum { Enum_02020b98_2613 = 0x989 };
enum { Enum_02020b98_8 = 4 };
#else
enum { Enum_02020b98_2613 = 0xa35 };
enum { Enum_02020b98_8 = 8 };
#endif

#include "Filesystem/BackgroundLoader.h"
#include "std_library_functions.h"

extern "C" void* GetZone3D_02012fe4(void);
extern int data_020ef460;
extern char data_020ef587;
extern char data_020ef58f;

// USA: QueueMinimapScript_02020b98
extern "C" ARM int QueueMinimapScript_02020b98(void* subScreenDisplay) {
    char scriptInnerFile[0x20];
    int loader = (int)BackgroundLoader::GetInstance();
    char* zone = (char*)GetZone3D_02012fe4();
    sprintf(scriptInnerFile, &data_020ef587, (void*)(zone + 0x26));
    int loadTaskId = ((BackgroundLoader*)(loader))->QueueLoadFileInGP2((const char*)(*(int*)((char*)&data_020ef460 + Enum_02020b98_8)), (const char*)((int)scriptInnerFile), (SafeAllocator*)(0));
    strcpy((char*)subScreenDisplay + Enum_02020b98_2613, zone + 0x26);
    strcpy((char*)subScreenDisplay + 0x548, &data_020ef58f);
    return loadTaskId;
}
