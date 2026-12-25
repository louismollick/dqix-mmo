#include <globaldefs.h>

extern "C" int func_ov001_02164624(int, int);
extern int gEventObjectSlots_ov001_02165884;

// USA: func_ov001_02159b04
extern "C" ARM int func_ov001_02159b04(void* arg0, void* arg1) {
    return func_ov001_02164624(gEventObjectSlots_ov001_02165884, *(int*)((char*)arg1 + 0x70)) == 0;
}
