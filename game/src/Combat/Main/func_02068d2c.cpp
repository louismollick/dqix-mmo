#include <globaldefs.h>

extern "C" int StartsWithVowel_02067f9c(int* noun, int text, int font);

// USA: func_02068d2c
extern "C" ARM int func_02068d2c(int arg0, void* arg1, int font) {
    int* var0 = *(int**)((char*)arg1 + 0x10);
    if (var0 != NULL) {
        return StartsWithVowel_02067f9c(var0, *var0, font) == 0;
    }
    return 0;
}
