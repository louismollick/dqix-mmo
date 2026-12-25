#include <globaldefs.h>
#include "std_library_functions.h"
#include "Filesystem/BackgroundLoader.h"

extern int data_ov001_021658b8;
extern int gEventFileLoadTaskIds_ov001_021658e0[];
extern const char gDataPathFormat_ov001_02165745[];
extern "C" void* GetScriptValueAsString_ov017_021d612c(void*);
extern "C" void func_ov001_0215ec94(void*, int);
extern "C" int func_ov001_0215ad3c(char*, char*, char*);

struct Struct_ov001_0215ed2c {
    int unknown_0_;
    char* unknown_4_;
};

// USA: func_ov001_0215ed2c
extern "C" ARM int func_ov001_0215ed2c(void* arg0, int arg1) {
    *(int*)((char*)&data_ov001_021658b8 + 0x88) = 0;
    int var6;
    for (var6 = 0; var6 < arg1; var6++) {
        void* var7 = GetScriptValueAsString_ov017_021d612c(arg0);
        arg0 = (char*)arg0 + 8;
        func_ov001_0215ec94(var7, var6);
    }
    return 1;
}
