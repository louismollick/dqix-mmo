#include <globaldefs.h>

extern "C" int StartsWithVowel_02067f9c(void* noun, int text);

// USA: func_02068ccc
extern "C" ARM int func_02068ccc(int arg0, unsigned char* arg1) {
    int* var0 = *(int**)(arg1 + 0x28);
    if (var0 != NULL) {
        return StartsWithVowel_02067f9c(var0, *var0) == 0;
    }
    return 0;
}
