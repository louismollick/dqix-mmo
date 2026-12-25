#if defined(jpn)
#define R(j,u) (j)
#else
#define R(j,u) (u)
#endif
#include <globaldefs.h>

#if defined(jpn)
#define func_0203ac40 func_0203a698
#endif

extern "C" void func_0203ac40(void*, int, int, int);
extern int gSoundEffectManager_02108760;
extern int gEventActionSoundHandle_ov001_0216587c;

// USA: func_ov001_02159990
extern "C" ARM int func_ov001_02159990(void* arg0) {
    func_0203ac40(&gSoundEffectManager_02108760, *(int*)((char*)arg0 + 0x10), 0, (int)&gEventActionSoundHandle_ov001_0216587c);
    return 0;
}
