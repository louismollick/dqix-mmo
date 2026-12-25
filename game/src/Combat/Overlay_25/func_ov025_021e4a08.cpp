#include <globaldefs.h>

#if defined(jpn)
enum { Enum_ov025_021e4a08_12 = 0x4 };
#else
enum { Enum_ov025_021e4a08_12 = 0xc };
#endif

#include "Filesystem/BackgroundLoader.h"

struct Struct_ov025_021ef988_9 { char unknown_0_[Enum_ov025_021e4a08_12]; void* pBACTState_c_; };
extern struct Struct_ov025_021ef988_9 data_ov025_021ef988;

extern "C" void* GetCurrentAllocator_ov025_021e8a54(char* bactResources);
extern "C" void FormatEffectFileName_ov025_021e278c(int arg0, char* outPath);
extern "C" int QueueBACTFileLoad_ov025_021e25a4(char* path);
extern "C" void AddBACTLoadTask_ov025_021eb05c(void* arg0, int taskId);

// USA: RunBACTLoadEffectFileCommand_ov025_021e4a08
extern "C" ARM int RunBACTLoadEffectFileCommand_ov025_021e4a08(unsigned char* command) {
    char var0[0x50];
    (int)BackgroundLoader::GetInstance();
    GetCurrentAllocator_ov025_021e8a54((char*)data_ov025_021ef988.pBACTState_c_);
    int var1 = *(int*)(command + 8);
    FormatEffectFileName_ov025_021e278c(var1, var0);
    int var2 = QueueBACTFileLoad_ov025_021e25a4(var0);
    AddBACTLoadTask_ov025_021eb05c(data_ov025_021ef988.pBACTState_c_, var2);
    return 1;
}
