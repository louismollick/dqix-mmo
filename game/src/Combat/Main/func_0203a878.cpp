#include <globaldefs.h>
extern "C" void ResetBattleNumberPopups_02039e7c(void*);

extern "C" void* DestroySPRSprite_0201c108(void* element);
extern "C" void* ConstructSPRSprite_0201c0e8(void* element);
extern "C" void __cxa_vec_ctor(void* arg0, int arg1, int arg2, void* arg3, void* arg4);

// USA: ConstructBattleNumberPopups_0203a878
extern "C" ARM void* ConstructBattleNumberPopups_0203a878(void* popups) {
    __cxa_vec_ctor(popups, 5, 0x88, (void*)ConstructSPRSprite_0201c0e8, (void*)DestroySPRSprite_0201c108);
    __cxa_vec_ctor((char*)popups + 0x2a8, 5, 0x88, (void*)ConstructSPRSprite_0201c0e8, (void*)DestroySPRSprite_0201c108);
    ResetBattleNumberPopups_02039e7c((void*)(popups));
    return popups;
}
