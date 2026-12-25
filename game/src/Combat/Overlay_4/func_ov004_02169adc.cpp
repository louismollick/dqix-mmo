#include <globaldefs.h>

extern "C" void func_ov023_021f6600(void* arg0, int arg1, int arg2);
extern "C" void func_ov023_021f65d4(void* arg0, int arg1, int arg2);
extern "C" void QueueMenuScriptEntry_ov011_021848a0(void* menu, int entryId);
extern void* gPalsMenu_ov004_02171030;

enum { Enum_ov004_02169adc_400 = 0x190 };

// USA: func_ov004_02169adc
extern "C" ARM int func_ov004_02169adc(void* arg0) {
    func_ov023_021f6600(arg0, 0x1e, 0x18);
    func_ov023_021f6600(arg0, 0x1f, 0x18);
    func_ov023_021f65d4(arg0, 2, 8);
    void* var0 = *(void**)((char*)gPalsMenu_ov004_02171030 + Enum_ov004_02169adc_400);
    if (!var0) return 0;
    if (*(unsigned char*)var0 != 0) {
        QueueMenuScriptEntry_ov011_021848a0(arg0, 0x48);
    }
    return 0;
}
