#include <globaldefs.h>
struct Struct_02064a08;

extern "C" int RunTrigger_020649b0(void*, int, void*);

// USA: func_02064a08
extern "C" ARM int func_02064a08(void* arg0, Struct_02064a08* arg1) {
    *(int*)((char*)arg0 + 0x498) = 0;
    return RunTrigger_020649b0(arg0, 0xf, (void*)arg1);
}
