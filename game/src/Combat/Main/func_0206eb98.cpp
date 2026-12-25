#include <globaldefs.h>

#if defined(jpn)
#define func_0206dfb0 func_0206f104
#endif

extern "C" int func_0206dfb0(int arg0, unsigned char* arg1, int arg2);

// USA: IsScriptFlagSet_0206eb98
extern "C" ARM int IsScriptFlagSet_0206eb98(unsigned char* flagManager, int scriptFlagIndex) {
    int flagIndex = scriptFlagIndex;
    if (flagIndex >= 0x400) {
        return func_0206dfb0((int)flagManager, flagManager + 0x8c, flagIndex + 0x6fa);
    }
    return func_0206dfb0((int)flagManager, flagManager + 0x8c, flagIndex);
}
