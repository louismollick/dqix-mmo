#include <globaldefs.h>

enum { Enum_020678bc_120 = 0x78, Enum_020678bc_76 = 0x4c, Enum_020678bc_88 = 0x58, Enum_020678bc_144 = 0x90, Enum_020678bc_6605 = 0x19cd, Enum_020678bc_64 = 0x40, Enum_020678bc_2388 = 0x954 };

struct SoundEffectManager_02108760;

extern "C" void ReleaseMessageTextGlyphs_0206b104(void* window);
struct Struct_020678bc;
extern "C" void func_0206b2c8(Struct_020678bc*, int, void*);
extern "C" void func_0205c840(char* arg0);
extern "C" void PlaySoundEffect_0205eaa0(struct SoundEffectManager_02108760* manager, int soundEffectIndex, int handle);
extern char gSoundEffectManager_02108760;

// JPN: func_0206917c
// USA: func_020678bc
extern "C" ARM void func_020678bc(char* arg0, int arg1) {
    int var0 = *(int*)(arg0 + Enum_020678bc_120);
    unsigned short* var1 = *(unsigned short**)(arg0 + Enum_020678bc_76);
    unsigned short var2 = var1[var0];
    int var3 = (var2 == 0xff06);
    int var4 = (var2 == 0xff07);

    switch (arg1) {
    case 0:
        ReleaseMessageTextGlyphs_0206b104(arg0);
        if (!var3) {
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        }
        func_0206b2c8((Struct_020678bc*)arg0, 0xff14, *(void**)(arg0 + Enum_020678bc_88));
        func_0205c840(arg0 + Enum_020678bc_144);
        *(unsigned char*)(arg0 + Enum_020678bc_6605) = 1;
        *(int*)(arg0 + Enum_020678bc_64) = 0;
        return;
    case 1:
        if (!var3 && !var4) {
            PlaySoundEffect_0205eaa0((struct SoundEffectManager_02108760*)&gSoundEffectManager_02108760, 1, 0);
        }
    case -2:
        *(int*)(arg0 + Enum_020678bc_2388) = 1;
        ReleaseMessageTextGlyphs_0206b104(arg0);
        func_0206b2c8((Struct_020678bc*)arg0, 0xff15, *(void**)(arg0 + Enum_020678bc_88));
        func_0205c840(arg0 + Enum_020678bc_144);
        *(unsigned char*)(arg0 + Enum_020678bc_6605) = 1;
        *(int*)(arg0 + Enum_020678bc_64) = 0;
        return;
    default:
        return;
    }
}

