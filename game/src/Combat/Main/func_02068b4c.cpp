#include <globaldefs.h>

extern "C" int StartsWithFrenchVowelSound_02067fec(void* noun, int text, int font);

// USA: func_02068b4c
extern "C" ARM int func_02068b4c(int arg0, unsigned char* arg1, int font) {
    int* var0 = *(int**)(arg1 + 0x10);
    if (var0 != NULL) {
        return StartsWithFrenchVowelSound_02067fec(var0, *var0, font) == 0;
    }
    return 0;
}
