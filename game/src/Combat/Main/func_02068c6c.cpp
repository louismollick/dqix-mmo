#include <globaldefs.h>

extern "C" int StartsWithVowel_02067f9c(int* noun, int text, int font);

// USA: func_02068c6c
extern "C" ARM int func_02068c6c(int arg0, unsigned char* arg1, int font) {
    int* var0 = *(int**)(arg1 + 0x18);
    if (var0 != NULL) {
        return StartsWithVowel_02067f9c(var0, *var0, font) == 0;
    }
    return 0;
}
