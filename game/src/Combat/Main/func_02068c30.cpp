#include <globaldefs.h>
#include "GameState/GameState.h"

extern "C" int StartsWithVowel_02067f9c(int noun, void* text, int font);

// USA: func_02068c30
extern "C" ARM int func_02068c30(GameState* arg0, int arg1, int arg2) {
    GameObject* var0 = arg0->GetUnknownGameObject();
    if (var0 != NULL) {
        return StartsWithVowel_02067f9c(0, var0->baseStats_, arg2) == 0;
    }
    return 0;
}
