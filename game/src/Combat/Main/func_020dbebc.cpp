#include <globaldefs.h>

struct Struct_020dbdc0;
struct EffectLoader_020dbd9c;
struct Struct_020dbebc;

extern "C" void func_020dbf70(struct Struct_020dbdc0* arg0);
extern "C" void InitEffectLoader_020dbd9c(struct EffectLoader_020dbd9c* effectLoader);
extern "C" void func_020dbedc(struct Struct_020dbebc* arg0);

// USA: ResetEffectLoader_020dbebc
extern "C" ARM void ResetEffectLoader_020dbebc(void* effectLoader) {
    func_020dbf70((struct Struct_020dbdc0*)effectLoader);
    func_020dbedc((struct Struct_020dbebc*)effectLoader);
    InitEffectLoader_020dbd9c((struct EffectLoader_020dbd9c*)effectLoader);
}
