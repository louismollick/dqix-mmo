#include <globaldefs.h>

#if defined(jpn)
#define func_ov005_0215cb4c func_ov005_0215df2c
#define LOW_REGION(j, u) (j)
#else
#define LOW_REGION(j, u) (u)
#endif

struct MusicManager_02109bf4_2;

struct Struct_ov005_02153954
{
    char unknown_0_[LOW_REGION(0x3d44, 0x3dcc)];
    unsigned int flags_3dcc_;
    char unknown_3dd0_[0x3df3 - 0x3dd0];
    unsigned char unknown_3df3_;
};

extern "C" void QueueJingle_0209c830(MusicManager_02109bf4_2* manager, int jingleIndex);
extern "C" int IsJinglePlaying_0209ca2c(void* manager);

extern "C" MusicManager_02109bf4_2 gMusicManager_02109bf4;

// USA: func_ov005_0215cb4c
extern "C" ARM int func_ov005_0215cb4c(Struct_ov005_02153954* arg0)
{
    if (!(arg0->flags_3dcc_ & 0x10000))
        return 0;
    unsigned char var0 = arg0->unknown_3df3_;
    if (var0 == 0)
    {
        QueueJingle_0209c830(&gMusicManager_02109bf4, 0x3d);
        arg0->unknown_3df3_++;
    }
    if (var0 == 1)
    {
        if (IsJinglePlaying_0209ca2c(&gMusicManager_02109bf4))
            return 1;
        arg0->flags_3dcc_ &= ~0x10000;
        arg0->unknown_3df3_ = 0;
        return 0;
    }
    return 1;
}
