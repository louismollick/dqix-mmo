#include <globaldefs.h>

extern "C" int StartsWithFrenchVowelSound_02067fec(void* noun, int text, int font);

// USA: func_02068a8c
extern "C" ARM int func_02068a8c(int arg0, unsigned char* arg1, int font) {
    unsigned int* var0 = *(unsigned int**)(arg1 + 0x1c);
    if (var0 != NULL) {
        return StartsWithFrenchVowelSound_02067fec(var0, var0[0], font) == 0;
    }
    return 0;
}
