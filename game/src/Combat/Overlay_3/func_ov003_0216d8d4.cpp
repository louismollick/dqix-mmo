#include <globaldefs.h>
#include "Resource/MessageSystem.h"
#include "Resource/StringList.h"
#if defined(jpn)
enum { Enum_ov003_0216d8d4_4900 = 0x11b4 };
#else
enum { Enum_ov003_0216d8d4_4900 = 0x1324 };
#endif

extern "C" int GetMessageWindow_020421a0();
extern "C" void ClearMessageParams_02046380(void);
struct Struct_0201099c_3;
struct Struct_02046574_2;
extern "C" void SetMessageString_02046574(struct Struct_02046574_2* window, int index, char* text);
struct MessageWindow_020465c0;
extern "C" void SetMessageNumber_020465c0(struct MessageWindow_020465c0* window, int index, int number);

// USA: func_ov003_0216d8d4
#if defined(jpn)
extern "C" ARM void func_ov003_0216d8d4(char* arg0, int arg1) {
#else
extern "C" ARM void func_ov003_0216d8d4(char* arg0, int arg1, int arg2, int arg3, int arg4) {
#endif
    MessageWindow_02021b84* var0 = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
#if !defined(jpn)
    ClearMessageParams_02046380();

    if (arg2 >= 0) {
        struct Struct_0201099c_3* var1 = (struct Struct_0201099c_3*)(arg0 + Enum_ov003_0216d8d4_4900);
        int var2 = ((int)((StringList*)(var1))->GetString((short)arg2));
        SetMessageString_02046574((struct Struct_02046574_2*)var0, 5, (char*)var2);
    }
    if (arg3 >= 0) {
        SetMessageNumber_020465c0((struct MessageWindow_020465c0*)var0, 1, arg3);
    }
    if (arg4 >= 0) {
        SetMessageNumber_020465c0((struct MessageWindow_020465c0*)var0, 0, arg4);
    }

#endif
    struct Struct_0201099c_3* var3 = (struct Struct_0201099c_3*)(arg0 + Enum_ov003_0216d8d4_4900);
    const char* var4 = (const char*)((int)((StringList*)(var3))->GetString((short)arg1));
#if defined(jpn)
    StartMessage_0204500c(var0, var4, 0);
#else
    StartMessage_0204500c(var0, var4, 0, 0xe3);
#endif

    var0->hasTextSound_19b2_ = 1;
    var0->textSoundType_99c_ = 2;
}
