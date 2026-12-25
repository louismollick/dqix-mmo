#include <globaldefs.h>

#if defined(jpn)
#define func_020d2ff0 func_020d4a54
#endif

extern "C" int func_020d2ff0(const char* arg0);
extern "C" void* memset(void* arg0, int arg1, int arg2);
extern "C" int sprintf(char* arg0, const char* arg1, ...);
extern char data_ov023_021fe144;

// USA: SetAccoladeEntryName_ov023_021f2304
extern "C" ARM void SetAccoladeEntryName_ov023_021f2304(void* entry, char* name) {
    if (name == NULL) {
        return;
    }
    memset((char*)entry + 0xc, 0, 0x38);
    sprintf((char*)entry + 0xc + func_020d2ff0((char*)entry + 0xc), &data_ov023_021fe144, name);
}
