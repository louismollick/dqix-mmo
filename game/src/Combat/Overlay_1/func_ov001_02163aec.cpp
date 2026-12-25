#include <globaldefs.h>

extern "C" void* GetZone3D_02012fe4(void);
extern "C" int GetZoneMusicIndex_0209cd50(int zoneId);
struct Struct_0209c3b4_2;
extern "C" void PlayMusic_0209c3b4(struct Struct_0209c3b4_2* manager, int musicIndex);
extern void* gMusicManager_02109bf4;

// USA: func_ov001_02163aec
extern "C" ARM int func_ov001_02163aec(void) {
    unsigned short var0 = *(unsigned short*)GetZone3D_02012fe4();
    int var1 = GetZoneMusicIndex_0209cd50(var0);
    PlayMusic_0209c3b4((struct Struct_0209c3b4_2*)&gMusicManager_02109bf4, var1);
    return 1;
}
