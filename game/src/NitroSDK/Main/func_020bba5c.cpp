#include <globaldefs.h>

extern "C" void LoadToMainBG3CharacterData(int, int, unsigned int);

// USA: func_020bba5c
extern "C" ARM void func_020bba5c(int arg0, int arg1, unsigned int arg2) {
    LoadToMainBG3CharacterData(arg0, arg1, arg2);
}
