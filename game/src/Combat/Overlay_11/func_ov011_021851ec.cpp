#define R(j,u) (u)
#include <globaldefs.h>

extern "C" void* GetMenuObjectList_ov011_021849c8(void*);
extern "C" unsigned int SetScriptRefInt_ov011_02184c68(unsigned int, unsigned int);
extern "C" void* GetCurrentMenu_ov017_021b2164();
extern "C" unsigned int func_ov023_021f6bc0(void*);

// USA: func_ov011_021851ec
extern "C" ARM unsigned int func_ov011_021851ec(unsigned int arg0) {
    void* objectList = GetMenuObjectList_ov011_021849c8(GetCurrentMenu_ov017_021b2164());
    SetScriptRefInt_ov011_02184c68(arg0, func_ov023_021f6bc0(objectList));
    return 1;
}
