#include <globaldefs.h>

struct BattleNumberPopups_0203a54c;

extern "C" void ReleaseBattleNumberPopupSprites_0203a54c(struct BattleNumberPopups_0203a54c* popups);
extern "C" void* DestroySPRSprite_0201c108(void* element);
extern "C" void DestroyArrayElements_0200ef44(void* elements, int elementCount, int elementSize, void* (*destructor)(void*));

// USA: func_0203a8d4
extern "C" ARM struct BattleNumberPopups_0203a54c* func_0203a8d4(struct BattleNumberPopups_0203a54c* arg0) {
    ReleaseBattleNumberPopupSprites_0203a54c(arg0);
    DestroyArrayElements_0200ef44((char*)arg0 + 0x2a8, 5, 0x88, DestroySPRSprite_0201c108);
    DestroyArrayElements_0200ef44(arg0, 5, 0x88, DestroySPRSprite_0201c108);
    return arg0;
}
