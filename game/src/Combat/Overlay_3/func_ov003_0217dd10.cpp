#include <globaldefs.h>
#include "Resource/MessageSystem.h"
#include "Resource/StringList.h"
enum { Enum_ov003_0217dd10_204 = 0xcc };

extern "C" int GetMessageWindow_020421a0();
struct Struct_0201099c_3;

// USA: func_ov003_0217dd10
extern "C" ARM void func_ov003_0217dd10(char* arg0, int arg1) {
    MessageWindow_02021b84* var0 = (MessageWindow_02021b84*)GetMessageWindow_020421a0();
    const char* var1 = (const char*)((int)((StringList*)((struct Struct_0201099c_3*)(arg0 + Enum_ov003_0217dd10_204)))->GetString((short)arg1));
    StartMessage_0204500c(var0, var1, 0, 0xe3);
    var0->hasTextSound_19b2_ = 1;
    var0->textSoundType_99c_ = 2;
}
